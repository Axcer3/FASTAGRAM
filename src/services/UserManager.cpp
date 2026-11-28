#include "services/UserManager.h"

#include <algorithm>

#include "core/PasswordHasher.h"
#include "core/RollNumber.h"
#include "core/Session.h"
#include "core/TextUtil.h"
#include "core/Theme.h"
#include "models/AdminAccount.h"
#include "models/BotAccount.h"
#include "models/FacultyAccount.h"
#include "models/SocietyAccount.h"
#include "models/StudentAccount.h"
#include "services/Services.h"

Account* UserManager::byId(int id) const { return s_.accounts().find(id); }

Account* UserManager::byUsername(const std::string& username) const {
    std::string u = TextUtil::lower(TextUtil::trim(username));
    for (const auto& a : s_.accounts().items())
        if (a->username() == u) return a.get();
    return nullptr;
}

Account* UserManager::current() const { return byId(Session::instance().userId()); }
int UserManager::currentId() const { return Session::instance().userId(); }

std::string UserManager::nameOf(int id) const {
    Account* a = byId(id);
    return a ? a->displayName() : "[deleted]";
}

std::string UserManager::handleOf(int id) const {
    Account* a = byId(id);
    return a ? "@" + a->username() : "@deleted";
}

void UserManager::save() {
    s_.accounts().save();
    s_.index().rebuildUsers(s_.accounts());
}

Result UserManager::signUp(const std::string& type, const std::string& username, const std::string& displayName,
                           const std::string& password, const std::string& extra) {
    std::string uname = TextUtil::lower(TextUtil::trim(username));
    if (!TextUtil::isValidUsername(uname))
        return Result::failure("Username: 3-20 characters, a-z, 0-9, _ or . only.");
    if (byUsername(uname)) return Result::failure("That username is already taken.");
    std::string dname = TextUtil::trim(displayName);
    if (dname.empty() || dname.size() > 30) return Result::failure("Enter a name (1-30 characters).");
    if (password.size() < 6) return Result::failure("Password must be at least 6 characters.");

    std::unique_ptr<Account> acc;
    if (type == "Student") {
        RollNumber roll(extra);
        if (!roll.valid()) return Result::failure("Roll number must look like 23K-0001.");
        for (const auto& a : s_.accounts().items()) {
            auto* st = dynamic_cast<StudentAccount*>(a.get());
            if (st && st->roll() == roll) return Result::failure("That roll number is already registered.");
        }
        acc = std::make_unique<StudentAccount>(uname, dname, roll);
    } else if (type == "Faculty") {
        acc = std::make_unique<FacultyAccount>(uname, dname, TextUtil::trim(extra));
    } else if (type == "Society") {
        acc = std::make_unique<SocietyAccount>(uname, dname, TextUtil::trim(extra));
    } else {
        return Result::failure("Choose an account type.");
    }
    acc->setPassword(password);
    Account* raw = s_.accounts().add(std::move(acc));
    ensureBot();
    save();
    s_.events().activity(raw->id(), "created a " + raw->typeName() + " account");
    return Result::success("Account created.");
}

Result UserManager::login(const std::string& username, const std::string& password) {
    Account* a = byUsername(username);
    if (!a || a->isBot() || !a->checkPassword(password)) return Result::failure("Wrong username or password.");
    Session::instance().login(a->id());
    Theme::instance().setDark(a->darkTheme());
    s_.config().set("last.user", a->username());
    s_.config().save();
    s_.events().activity(a->id(), "logged in");
    return Result::success("Welcome back, " + a->displayName() + "!");
}

void UserManager::logout() {
    if (Session::instance().loggedIn()) s_.events().activity(currentId(), "logged out");
    Session::instance().logout();
}

Result UserManager::switchTo(int userId) {
    Account* a = byId(userId);
    if (!a) return Result::failure("That account no longer exists.");
    const auto& known = Session::instance().remembered();
    if (std::find(known.begin(), known.end(), userId) == known.end())
        return Result::failure("Log in to that account first.");
    Session::instance().login(userId);
    Theme::instance().setDark(a->darkTheme());
    s_.events().activity(userId, "switched account");
    return Result::success("Switched to @" + a->username());
}

Result UserManager::changePassword(int userId, const std::string& oldPw, const std::string& newPw) {
    Account* a = byId(userId);
    if (!a) return Result::failure("Account not found.");
    if (!a->checkPassword(oldPw)) return Result::failure("Current password is wrong.");
    if (!a->setPassword(newPw)) return Result::failure("New password must be at least 6 characters.");
    save();
    s_.events().activity(userId, "changed password");
    return Result::success("Password changed.");
}

Result UserManager::deleteAccount(int userId) {
    Account* a = byId(userId);
    if (!a) return Result::failure("Account not found.");
    if (a->isBot()) return Result::failure("The practice partner cannot be deleted.");
    std::string name = a->username();
    s_.posts().commitPendingDelete();
    s_.posts().removeAllFor(userId);       // posts, their comments/notifications/images, likes and votes by the user
    s_.comments().removeAllFor(userId);
    s_.stories().removeAllFor(userId);
    s_.messages().removeAllFor(userId);
    s_.notifications().removeAllFor(userId);
    s_.groups().removeAllFor(userId);
    s_.follows().removeAllFor(userId);
    for (auto& acc : s_.accounts().items()) {  // saved posts of others never point at this account's posts any more
        for (int pid : acc->savedPosts())
            if (!s_.postRepo().find(pid)) acc->unsavePost(pid);
    }
    Session::instance().forget(userId);
    s_.accounts().remove(userId);
    s_.events().system("system", "deleted account @" + name);
    s_.saveAll();
    return Result::success("Account deleted.");
}

std::vector<Account*> UserManager::search(const std::string& query, int viewerId) const {
    std::string q = TextUtil::trim(query);
    if (!q.empty() && q[0] == '@') q.erase(0, 1);
    std::vector<Account*> out;
    if (q.empty()) return out;
    for (const auto& a : s_.accounts().items()) {
        if (s_.follows().blockedEither(viewerId, a->id())) continue;
        if (TextUtil::containsNoCase(a->username(), q) || TextUtil::containsNoCase(a->displayName(), q) ||
            TextUtil::containsNoCase(a->subtitle(), q))
            out.push_back(a.get());
        if (out.size() >= 30) break;
    }
    return out;
}

std::vector<Account*> UserManager::suggestions(int viewerId, std::size_t n) const {
    std::vector<int> mine = s_.follows().following(viewerId);
    std::vector<std::pair<int, Account*>> scored;
    for (const auto& a : s_.accounts().items()) {
        int id = a->id();
        if (id == viewerId || s_.follows().blockedEither(viewerId, id)) continue;
        if (s_.follows().isFollowing(viewerId, id) || s_.follows().hasRequested(viewerId, id)) continue;
        int mutual = 0;
        for (int f : mine)
            if (s_.follows().isFollowing(f, id)) ++mutual;
        scored.emplace_back(mutual * 100 + s_.follows().followerCount(id), a.get());
    }
    std::sort(scored.begin(), scored.end(),
              [](const auto& x, const auto& y) { return x.first > y.first; });
    std::vector<Account*> out;
    for (std::size_t i = 0; i < scored.size() && i < n; ++i) out.push_back(scored[i].second);
    return out;
}

Account* UserManager::ensureBot() {
    for (const auto& a : s_.accounts().items())
        if (a->isBot()) return a.get();
    auto bot = std::make_unique<BotAccount>("fast.buddy", "FAST Buddy");
    bot->setBio("Your practice partner: try interview answers, intros and small talk with me.");
    bot->setAvatarSeed(3);
    bot->setPassword(PasswordHasher::makeSalt() + PasswordHasher::makeSalt());  // bots never log in
    return s_.accounts().add(std::move(bot));
}

Account* UserManager::ensureAdmin() {
    for (const auto& a : s_.accounts().items())
        if (a->isAdmin()) return a.get();
    if (byUsername("admin")) return nullptr;  // the name is taken by an ordinary account
    auto admin = std::make_unique<AdminAccount>("admin", "FAST Admin");
    admin->setBio("Campus moderator.");
    admin->setAvatarSeed(7);
    admin->setPassword("password1");
    Account* raw = s_.accounts().add(std::move(admin));
    save();
    return raw;
}

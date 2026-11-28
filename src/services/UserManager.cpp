#include "services/UserManager.h"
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
using namespace std;

Account *UserManager::byId(int id) const
{
    return s_.accounts().find(id);
}

Account *UserManager::byUsername(const string &username) const
{
    string u = TextUtil::lower(TextUtil::trim(username));
    auto &items = s_.accounts().items();
    for (int i = 0; i < (int)items.size(); i++)
    {
        if (items[i]->username() == u)
            return items[i].get();
    }
    return nullptr;
}

Account *UserManager::current() const
{
    return byId(Session::instance().userId());
}

int UserManager::currentId() const
{
    return Session::instance().userId();
}

string UserManager::nameOf(int id) const
{
    Account *a = byId(id);
    return a ? a->displayName() : "[deleted]";
}

string UserManager::handleOf(int id) const
{
    Account *a = byId(id);
    return a ? "@" + a->username() : "@deleted";
}

void UserManager::save()
{
    s_.accounts().save();
    s_.index().rebuildUsers(s_.accounts());
}

Result UserManager::signUp(const string &type, const string &username, const string &displayName,
                           const string &password, const string &extra)
{
    string uname = TextUtil::lower(TextUtil::trim(username));
    if (!TextUtil::isValidUsername(uname))
        return Result::failure("Username: 3-20 characters, a-z, 0-9, _ or . only.");
    if (byUsername(uname))
        return Result::failure("That username is already taken.");
    string dname = TextUtil::trim(displayName);
    if (dname.empty() || dname.size() > 30)
        return Result::failure("Enter a name (1-30 characters).");
    if (password.size() < 6)
        return Result::failure("Password must be at least 6 characters.");

    unique_ptr<Account> acc;
    if (type == "Student")
    {
        RollNumber roll(extra);
        if (!roll.valid())
            return Result::failure("Roll number must look like 23K-0001.");
        auto &items = s_.accounts().items();
        for (int i = 0; i < (int)items.size(); i++)
        {
            auto *st = dynamic_cast<StudentAccount *>(items[i].get());
            if (st && st->roll() == roll)
                return Result::failure("That roll number is already registered.");
        }
        acc = make_unique<StudentAccount>(uname, dname, roll);
    }
    else if (type == "Faculty")
    {
        acc = make_unique<FacultyAccount>(uname, dname, TextUtil::trim(extra));
    }
    else if (type == "Society")
    {
        acc = make_unique<SocietyAccount>(uname, dname, TextUtil::trim(extra));
    }
    else
    {
        return Result::failure("Choose an account type.");
    }

    acc->setPassword(password);
    Account *raw = s_.accounts().add(move(acc));
    ensureBot();
    save();
    s_.events().activity(raw->id(), "created a " + raw->typeName() + " account");
    return Result::success("Account created.");
}

Result UserManager::login(const string &username, const string &password)
{
    Account *a = byUsername(username);
    if (!a || a->isBot() || !a->checkPassword(password))
        return Result::failure("Wrong username or password.");
    Session::instance().login(a->id());
    Theme::instance().setDark(a->darkTheme());
    s_.config().set("last.user", a->username());
    s_.config().save();
    s_.events().activity(a->id(), "logged in");
    return Result::success("Welcome back, " + a->displayName() + "!");
}

void UserManager::logout()
{
    if (Session::instance().loggedIn())
        s_.events().activity(currentId(), "logged out");
    Session::instance().logout();
}

Result UserManager::switchTo(int userId)
{
    Account *a = byId(userId);
    if (!a)
        return Result::failure("That account no longer exists.");
    const vector<int> &known = Session::instance().remembered();
    bool found = false;
    for (int i = 0; i < (int)known.size(); i++)
        if (known[i] == userId)
        {
            found = true;
            break;
        }
    if (!found)
        return Result::failure("Log in to that account first.");
    Session::instance().login(userId);
    Theme::instance().setDark(a->darkTheme());
    s_.events().activity(userId, "switched account");
    return Result::success("Switched to @" + a->username());
}

Result UserManager::changePassword(int userId, const string &oldPw, const string &newPw)
{
    Account *a = byId(userId);
    if (!a)
        return Result::failure("Account not found.");
    if (!a->checkPassword(oldPw))
        return Result::failure("Current password is wrong.");
    if (!a->setPassword(newPw))
        return Result::failure("New password must be at least 6 characters.");
    save();
    s_.events().activity(userId, "changed password");
    return Result::success("Password changed.");
}

Result UserManager::deleteAccount(int userId)
{
    Account *a = byId(userId);
    if (!a)
        return Result::failure("Account not found.");
    if (a->isBot())
        return Result::failure("The practice partner cannot be deleted.");
    string name = a->username();

    s_.posts().commitPendingDelete();
    s_.posts().removeAllFor(userId);
    s_.comments().removeAllFor(userId);
    s_.stories().removeAllFor(userId);
    s_.messages().removeAllFor(userId);
    s_.notifications().removeAllFor(userId);
    s_.groups().removeAllFor(userId);
    s_.follows().removeAllFor(userId);

    auto &items = s_.accounts().items();
    for (int i = 0; i < (int)items.size(); i++)
    {
        vector<int> saved = items[i]->savedPosts();
        for (int j = 0; j < (int)saved.size(); j++)
        {
            if (!s_.postRepo().find(saved[j]))
                items[i]->unsavePost(saved[j]);
        }
    }

    Session::instance().forget(userId);
    s_.accounts().remove(userId);
    s_.events().system("system", "deleted account @" + name);
    s_.saveAll();
    return Result::success("Account deleted.");
}

vector<Account *> UserManager::search(const string &query, int viewerId) const
{
    string q = TextUtil::trim(query);
    if (!q.empty() && q[0] == '@')
        q.erase(0, 1);
    vector<Account *> out;
    if (q.empty())
        return out;

    auto &items = s_.accounts().items();
    for (int i = 0; i < (int)items.size(); i++)
    {
        if (s_.follows().blockedEither(viewerId, items[i]->id()))
            continue;
        if (TextUtil::containsNoCase(items[i]->username(), q) ||
            TextUtil::containsNoCase(items[i]->displayName(), q) ||
            TextUtil::containsNoCase(items[i]->subtitle(), q))
        {
            out.push_back(items[i].get());
            if (out.size() >= 30)
                break;
        }
    }
    return out;
}

vector<Account *> UserManager::suggestions(int viewerId, size_t n) const
{
    vector<int> mine = s_.follows().following(viewerId);
    vector<pair<int, Account *>> scored;

    auto &items = s_.accounts().items();
    for (int i = 0; i < (int)items.size(); i++)
    {
        int id = items[i]->id();
        if (id == viewerId || s_.follows().blockedEither(viewerId, id))
            continue;
        if (s_.follows().isFollowing(viewerId, id) || s_.follows().hasRequested(viewerId, id))
            continue;

        int mutual = 0;
        for (int j = 0; j < (int)mine.size(); j++)
            if (s_.follows().isFollowing(mine[j], id))
                ++mutual;

        scored.push_back(make_pair(mutual * 100 + s_.follows().followerCount(id), items[i].get()));
    }

    // Bubble sort by score (descending)
    for (int i = 0; i < (int)scored.size(); i++)
    {
        for (int j = 0; j < (int)scored.size() - 1 - i; j++)
        {
            if (scored[j].first < scored[j + 1].first)
                swap(scored[j], scored[j + 1]);
        }
    }

    vector<Account *> out;
    for (int i = 0; i < (int)scored.size() && i < (int)n; i++)
        out.push_back(scored[i].second);
    return out;
}

Account *UserManager::ensureBot()
{
    auto &items = s_.accounts().items();
    for (int i = 0; i < (int)items.size(); i++)
        if (items[i]->isBot())
            return items[i].get();

    auto bot = make_unique<BotAccount>("fast.buddy", "FAST Buddy");
    bot->setBio("Your practice partner: try interview answers, intros and small talk with me.");
    bot->setAvatarSeed(3);
    bot->setPassword(PasswordHasher::makeSalt() + PasswordHasher::makeSalt());
    return s_.accounts().add(move(bot));
}

Account *UserManager::ensureAdmin()
{
    auto &items = s_.accounts().items();
    for (int i = 0; i < (int)items.size(); i++)
        if (items[i]->isAdmin())
            return items[i].get();

    if (byUsername("admin"))
        return nullptr;

    auto admin = make_unique<AdminAccount>("admin", "FAST Admin");
    admin->setBio("Campus moderator.");
    admin->setAvatarSeed(7);
    admin->setPassword("password1");
    Account *raw = s_.accounts().add(move(admin));
    save();
    return raw;
}
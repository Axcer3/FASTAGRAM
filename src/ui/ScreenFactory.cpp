#include "ui/ScreenFactory.h"

#include "ui/screens/ActivityLogScreen.h"
#include "ui/screens/BoardScreen.h"
#include "ui/screens/ChatListScreen.h"
#include "ui/screens/ChatScreen.h"
#include "ui/screens/EditProfileScreen.h"
#include "ui/screens/GroupScreen.h"
#include "ui/screens/LoginScreen.h"
#include "ui/screens/MainScreen.h"
#include "ui/screens/PeopleListScreen.h"
#include "ui/screens/PostDetailScreen.h"
#include "ui/screens/PostListScreen.h"
#include "ui/screens/ProfileScreen.h"
#include "ui/screens/SettingsScreen.h"
#include "ui/screens/SignUpScreen.h"
#include "ui/screens/StoryViewerScreen.h"
#include "ui/screens/StudyGroupsScreen.h"
#include "ui/screens/TagFeedScreen.h"

std::unique_ptr<Screen> ScreenFactory::makeLogin(AppContext& ctx, bool addingAccount) {
    return std::make_unique<LoginScreen>(ctx, addingAccount);
}
std::unique_ptr<Screen> ScreenFactory::makeSignUp(AppContext& ctx) { return std::make_unique<SignUpScreen>(ctx); }
std::unique_ptr<Screen> ScreenFactory::makeMain(AppContext& ctx) { return std::make_unique<MainScreen>(ctx); }

void ScreenFactory::openPost(AppContext& ctx, int postId) { ctx.nav.push(std::make_unique<PostDetailScreen>(ctx, postId)); }

void ScreenFactory::openProfile(AppContext& ctx, int userId) {
    if (userId == ctx.me()) {
        ctx.nav.switchTab(4);  // your own profile lives in the tab bar
        return;
    }
    ctx.nav.push(std::make_unique<ProfileScreen>(ctx, userId));
}

void ScreenFactory::openChat(AppContext& ctx, int userId) { ctx.nav.push(std::make_unique<ChatScreen>(ctx, userId)); }
void ScreenFactory::openChatList(AppContext& ctx) { ctx.nav.push(std::make_unique<ChatListScreen>(ctx)); }
void ScreenFactory::openTag(AppContext& ctx, const std::string& tag) { ctx.nav.push(std::make_unique<TagFeedScreen>(ctx, tag)); }

void ScreenFactory::openStories(AppContext& ctx, int authorId, bool highlights, const std::string& highlightTitle) {
    ctx.nav.push(std::make_unique<StoryViewerScreen>(ctx, authorId, highlights, highlightTitle));
}

void ScreenFactory::openLink(AppContext& ctx, const std::string& link) {
    if (link.size() < 2) return;
    if (link[0] == '#') {
        openTag(ctx, link.substr(1));
    } else if (link[0] == '@') {
        Account* a = ctx.services.users().byUsername(link.substr(1));
        if (a) openProfile(ctx, a->id());
        else ctx.nav.toast("No account called " + link + ".", ToastKind::Error);
    }
}

void ScreenFactory::openBoard(AppContext& ctx) { ctx.nav.push(std::make_unique<BoardScreen>(ctx)); }
void ScreenFactory::openSettings(AppContext& ctx) { ctx.nav.push(std::make_unique<SettingsScreen>(ctx)); }
void ScreenFactory::openEditProfile(AppContext& ctx) { ctx.nav.push(std::make_unique<EditProfileScreen>(ctx)); }

void ScreenFactory::openFollowers(AppContext& ctx, int userId) {
    ctx.nav.push(std::make_unique<PeopleListScreen>(ctx, PeopleListScreen::Mode::Followers, userId));
}
void ScreenFactory::openFollowing(AppContext& ctx, int userId) {
    ctx.nav.push(std::make_unique<PeopleListScreen>(ctx, PeopleListScreen::Mode::Following, userId));
}
void ScreenFactory::openFollowRequests(AppContext& ctx) {
    ctx.nav.push(std::make_unique<PeopleListScreen>(ctx, PeopleListScreen::Mode::Requests));
}
void ScreenFactory::openBlocked(AppContext& ctx) {
    ctx.nav.push(std::make_unique<PeopleListScreen>(ctx, PeopleListScreen::Mode::Blocked));
}

void ScreenFactory::openSavedPosts(AppContext& ctx) { ctx.nav.push(std::make_unique<PostListScreen>(ctx, PostListScreen::Mode::Saved)); }
void ScreenFactory::openArchive(AppContext& ctx) { ctx.nav.push(std::make_unique<PostListScreen>(ctx, PostListScreen::Mode::Archive)); }
void ScreenFactory::openDrafts(AppContext& ctx) { ctx.nav.push(std::make_unique<PostListScreen>(ctx, PostListScreen::Mode::Drafts)); }

void ScreenFactory::openStudyGroups(AppContext& ctx) { ctx.nav.push(std::make_unique<StudyGroupsScreen>(ctx)); }
void ScreenFactory::openGroup(AppContext& ctx, int groupId) { ctx.nav.push(std::make_unique<GroupScreen>(ctx, groupId)); }
void ScreenFactory::openActivityLog(AppContext& ctx) { ctx.nav.push(std::make_unique<ActivityLogScreen>(ctx)); }
void ScreenFactory::openLogin(AppContext& ctx, bool addingAccount) { ctx.nav.push(makeLogin(ctx, addingAccount)); }

void ScreenFactory::pickPerson(AppContext& ctx, const std::string& title, std::function<void(int)> onPick) {
    ctx.nav.push(std::make_unique<PeopleListScreen>(ctx, PeopleListScreen::Mode::Pick, 0, title, std::move(onPick)));
}

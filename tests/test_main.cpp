// Headless tests for the logic layers (core, models, services). No window or raylib is needed.
//   cmake --build build --target fastagram_tests && ./build/fastagram_tests
#include <cstdio>
#include <filesystem>
#include <functional>
#include <sstream>
#include <string>
#include <vector>

#include "core/EventBus.h"
#include "core/Filter.h"
#include "core/Picture.h"
#include "models/AdminAccount.h"
#include "models/Badge.h"
#include "models/CarouselPost.h"
#include "models/LostFoundPost.h"
#include "models/PhotoPost.h"
#include "models/StudentAccount.h"
#include "services/ModelFactory.h"
#include "services/Services.h"

namespace fs = std::filesystem;

static int g_checks = 0, g_failed = 0;
#define CHECK(cond)                                                                    \
    do {                                                                               \
        ++g_checks;                                                                    \
        if (!(cond)) {                                                                 \
            ++g_failed;                                                                \
            std::printf("  FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond);              \
        }                                                                              \
    } while (0)

struct Test { const char* name; std::function<void()> fn; };
static std::vector<Test>& tests() { static std::vector<Test> t; return t; }
struct Reg { Reg(const char* n, std::function<void()> f) { tests().push_back({n, std::move(f)}); } };
#define TEST(name) static void name(); static Reg reg_##name(#name, name); static void name()

// A throw-away data folder with a few accounts.
struct World {
    std::string dir;
    std::unique_ptr<Services> s;
    int alice = 0, bilal = 0, sara = 0, admin = 0;
    explicit World(const std::string& tag) {
        dir = (fs::temp_directory_path() / ("fastagram_test_" + tag)).string();
        fs::remove_all(dir);
        s = std::make_unique<Services>(dir);
        s->config().set("sample.data", false);
        s->users().signUp("Student", "alice", "Alice", "password1", "22K-4001");
        s->users().signUp("Student", "bilal", "Bilal", "password1", "23K-0123");
        s->users().signUp("Student", "sara", "Sara", "password1", "21L-5566");
        s->users().ensureAdmin();
        alice = s->users().byUsername("alice")->id();
        bilal = s->users().byUsername("bilal")->id();
        sara = s->users().byUsername("sara")->id();
        admin = s->users().byUsername("admin")->id();
    }
    ~World() { s.reset(); fs::remove_all(dir); }
    Post* post(int author, const std::string& caption = "hello") {
        return s->posts().publish(std::make_unique<PhotoPost>(author, caption, "gen:1"));
    }
};

static Picture sample() {
    Picture p(4, 4);
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 4; ++x) {
            p.at(x, y, 0) = static_cast<std::uint8_t>(40 + 50 * x);
            p.at(x, y, 1) = static_cast<std::uint8_t>(90 + 10 * y);
            p.at(x, y, 2) = static_cast<std::uint8_t>(200 - 30 * x);
            p.at(x, y, 3) = 255;
        }
    return p;
}

// ---------------------------------------------------------------- Picture (Rule of Three)
TEST(picture_copy_is_deep) {
    Picture a = sample();
    Picture b(a);                         // copy constructor
    CHECK(a == b);
    CHECK(a.data() != b.data());          // separate buffers
    b.at(0, 0, 0) = 1;
    CHECK(a.at(0, 0, 0) == 40);           // changing the copy leaves the original alone
}
TEST(picture_assignment_is_deep_and_self_safe) {
    Picture a = sample(), b(2, 2);
    b = a;                                // copy assignment replaces the 2x2 buffer
    CHECK(b.width() == 4 && b == a && b.data() != a.data());
    Picture* alias = &a;
    a = *alias;                           // self-assignment must not free the buffer
    CHECK(a.width() == 4 && a.at(3, 3, 3) == 255);
    Picture empty;
    a = empty;
    CHECK(a.empty() && a.width() == 0);
}
TEST(picture_destructor_runs_cleanly) {
    for (int i = 0; i < 200; ++i) { Picture p = sample(); Picture q = p; q = p; }   // run under ASan/valgrind to prove no leaks
    CHECK(true);
}

// ---------------------------------------------------------------- Filters
TEST(grayscale_full_and_zero) {
    Picture a = sample();
    GrayscaleFilter g(100);
    g(a);
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 4; ++x) CHECK(a.at(x, y, 0) == a.at(x, y, 1) && a.at(x, y, 1) == a.at(x, y, 2));
    Picture b = sample(), orig = sample();
    GrayscaleFilter zero(0);
    zero(b);
    CHECK(b == orig);                      // strength 0 changes nothing
    Picture half = sample();
    GrayscaleFilter(50)(half);
    CHECK(!(half == orig) && !(half == a));   // 50 % sits between original and grey
}
TEST(brightness_contrast_direction) {
    Picture up = sample(), down = sample(), orig = sample();
    BrightnessFilter(40)(up);
    BrightnessFilter(-40)(down);
    CHECK(up.at(1, 1, 0) > orig.at(1, 1, 0) && down.at(1, 1, 0) < orig.at(1, 1, 0));
    Picture hi = sample(), flat = sample();
    ContrastFilter(60)(hi);
    ContrastFilter(-100)(flat);
    CHECK(hi.at(3, 0, 0) >= orig.at(3, 0, 0));                 // bright stays bright
    CHECK(flat.at(0, 0, 0) == 128 && flat.at(3, 3, 2) == 128);  // -100 % = flat grey
    Picture sat = sample();
    BrightnessFilter(100)(sat);
    CHECK(sat.at(2, 2, 1) == 255);                              // clamps, never wraps
}
TEST(blur_smooths) {
    Picture a(8, 1);
    for (int x = 0; x < 8; ++x) for (int c = 0; c < 4; ++c) a.at(x, 0, c) = (x % 2) ? 255 : 0;
    Picture orig = a;
    BlurFilter(100)(a);
    int diff = std::abs(a.at(3, 0, 0) - a.at(4, 0, 0));
    CHECK(diff < std::abs(orig.at(3, 0, 0) - orig.at(4, 0, 0)));
    Picture none = orig;
    BlurFilter(0)(none);
    CHECK(none == orig);
}
TEST(strength_is_clamped_to_each_filters_range) {
    GrayscaleFilter g; g.setStrength(500); CHECK(g.strength() == 100);
    g.setStrength(-5); CHECK(g.strength() == 0);
    BrightnessFilter b; b.setStrength(-500); CHECK(b.strength() == -100);
}
TEST(filters_stack_in_order) {
    FilterStack ab, ba;
    ab.add(FilterStack::makeFilter('b', 50)).add(FilterStack::makeFilter('c', 60));
    ba.add(FilterStack::makeFilter('c', 60)).add(FilterStack::makeFilter('b', 50));
    Picture p1 = sample(), p2 = sample(), plain = sample();
    ab(p1);
    ba(p2);
    CHECK(!(p1 == p2));            // order matters, so stacking really applies one after the other
    CHECK(!(p1 == plain));
    FilterStack twice = ab;        // adding a filter of the same kind replaces it instead of doubling it
    twice.add(FilterStack::makeFilter('b', 10));
    CHECK(twice.size() == 2 && twice.find('b')->strength() == 10);
}
TEST(filter_stack_copy_spec_and_presets) {
    FilterStack a;
    a.add(FilterStack::makeFilter('g', 70)).add(FilterStack::makeFilter('u', 20));
    FilterStack b = a;
    b.find('g')->setStrength(10);
    CHECK(a.find('g')->strength() == 70);                   // deep copy
    CHECK(a.spec() == "g70,u20");
    FilterStack back = FilterStack::fromSpec(a.spec());
    CHECK(back.spec() == a.spec());
    CHECK(FilterStack::fromSpec("zz,g,x9,b-30").spec() == "b-30");   // junk skipped
    CHECK(FilterStack::fromPreset(0).empty());
    CHECK(FilterStack::fromPreset(1).has('g'));
    CHECK(FilterStack::fromPreset(5).size() == 2);
    for (char c : FilterStack::availableCodes()) CHECK(FilterStack::makeFilter(c) != nullptr);
    CHECK(FilterStack::makeFilter('?') == nullptr);
}

// ---------------------------------------------------------------- Likeable
TEST(likeable_shared_by_posts_and_comments) {
    World w("like");
    Post* p = w.post(w.alice);
    Likeable* asPost = p;
    CHECK(asPost->toggleLike(w.bilal) && asPost->likeCount() == 1 && asPost->likedBy(w.bilal));
    CHECK(!asPost->toggleLike(w.bilal) && asPost->likeCount() == 0);
    CHECK(w.s->comments().add(p->id(), w.bilal, 0, "nice"));
    Comment* c = w.s->commentRepo().items().front().get();
    Likeable* asComment = c;
    CHECK(asComment->toggleLike(w.alice) && c->likeCount() == 1);
}

// ---------------------------------------------------------------- Badges
TEST(badges_decide_for_themselves) {
    BadgeStats s;
    CHECK(BadgeCatalog::earnedNames(s).empty());
    s.posts = 1;
    CHECK(BadgeCatalog::earnedNames(s).size() == 1);
    s.posts = 10; s.followers = 10; s.streakDays = 4; s.likesReceived = 25;
    auto names = BadgeCatalog::earnedNames(s);
    CHECK(names.size() == 5);
    CHECK(names.back() == "4-day streak");
    FirstPostBadge f;
    CHECK(f.clone()->earned(BadgeStats{1, 0, 0, 0}));
    StudentAccount acc("alice", "Alice", RollNumber("22K-4001"));
    CHECK(acc.badges(0, 0, Time::now()).empty());
    CHECK(acc.badges(1, 0, Time::now()).size() == 1);
}

// ---------------------------------------------------------------- Admin and permissions
TEST(admin_account_permissions_are_polymorphic) {
    World w("admin");
    Account* adm = w.s->users().byId(w.admin);
    Account* stu = w.s->users().byId(w.alice);
    CHECK(adm->isAdmin() && adm->typeName() == "Admin" && !stu->isAdmin());
    CHECK(stu->canDeletePost(stu->id()) && !stu->canDeletePost(w.bilal));
    CHECK(adm->canDeletePost(w.bilal) && !adm->canEditPost(w.bilal));
    CHECK(adm->canDeleteComment(w.bilal, w.alice));
    CHECK(!stu->canDeleteComment(w.bilal, w.sara));
    CHECK(!w.s->users().signUp("Admin", "evil", "Evil", "password1", "").ok());   // cannot self-register as admin
    CHECK(w.s->users().ensureAdmin() == adm);                                     // only one is ever created
}
TEST(post_delete_and_edit_follow_account_rules) {
    World w("perm");
    Post* p = w.post(w.alice);
    int id = p->id();
    CHECK(!w.s->posts().remove(id, w.bilal).ok());          // another student: refused
    CHECK(!w.s->posts().edit(id, w.admin, "x").ok());       // admin may not rewrite someone's words
    CHECK(w.s->posts().edit(id, w.alice, "mine").ok());
    CHECK(w.s->posts().remove(id, w.admin).ok());           // admin deletes any post
    CHECK(w.s->posts().find(id) == nullptr);
    CHECK(!w.s->posts().undoDelete(w.alice).ok());          // undo belongs to whoever deleted it
    CHECK(w.s->posts().undoDelete(w.admin).ok() && w.s->posts().find(id) != nullptr);
    CHECK(w.s->posts().remove(id, w.alice).ok());
    std::string log = w.dir + "/moderation.log";
    std::ifstream f(log);
    std::stringstream ss; ss << f.rdbuf();
    CHECK(ss.str().find("removed post #") != std::string::npos);   // only the admin's removal is audited
    CHECK(ss.str().find("admin#" + std::to_string(w.admin)) != std::string::npos);
}
TEST(admin_account_survives_save_and_load) {
    World w("adminio");
    w.s->saveAll();
    Services again(w.dir);
    again.loadAll();
    Account* a = again.users().byUsername("admin");
    CHECK(a && a->isAdmin() && a->checkPassword("password1"));
}

// ---------------------------------------------------------------- Comments
TEST(replies_nest_at_every_level) {
    World w("thread");
    Post* p = w.post(w.alice);
    CommentManager& cm = w.s->comments();
    CHECK(cm.add(p->id(), w.bilal, 0, "top"));
    int top = w.s->commentRepo().items().back()->id();
    CHECK(cm.add(p->id(), w.sara, top, "reply 1"));
    int r1 = w.s->commentRepo().items().back()->id();
    CHECK(cm.add(p->id(), w.alice, r1, "reply 2 (to a reply)"));
    int r2 = w.s->commentRepo().items().back()->id();
    CHECK(cm.add(p->id(), w.bilal, r2, "reply 3"));
    CHECK(w.s->commentRepo().find(r2)->parentId() == r1);   // no longer flattened to one level
    auto tree = cm.thread(p->id(), w.alice);
    CHECK(tree.size() == 1 && tree[0].totalReplies() == 3);
    CHECK(tree[0].replies[0].replies[0].replies[0].depth == 3);
    CHECK(cm.depthOf(r2) == 2);
    CHECK(cm.forPost(p->id(), w.alice).size() == 4);
    CHECK(cm.add(p->id(), w.sara, 0, "second top"));
    CHECK(cm.thread(p->id(), w.alice).size() == 2);
}
TEST(deleting_a_comment_deletes_its_whole_subtree) {
    World w("cdel");
    Post* p = w.post(w.alice);
    CommentManager& cm = w.s->comments();
    cm.add(p->id(), w.bilal, 0, "top");
    int top = w.s->commentRepo().items().back()->id();
    cm.add(p->id(), w.sara, top, "r1");
    int r1 = w.s->commentRepo().items().back()->id();
    cm.add(p->id(), w.alice, r1, "r2");
    cm.add(p->id(), w.alice, 0, "other thread");
    CHECK(!cm.remove(r1, w.sara + 99).ok());
    CHECK(cm.remove(r1, w.sara).ok());                       // author removes r1 -> r2 goes with it
    CHECK(cm.countFor(p->id()) == 2);
    CHECK(cm.remove(top, w.admin).ok());                     // admin removes anyone's comment
    CHECK(cm.countFor(p->id()) == 1);
}
TEST(restricted_commenters_hide_their_whole_branch) {
    World w("chide");
    Post* p = w.post(w.alice);
    w.s->comments().add(p->id(), w.bilal, 0, "top");
    CHECK(w.s->comments().thread(p->id(), w.sara).size() == 1);
    w.s->follows().block(w.sara, w.bilal);
    CHECK(w.s->comments().thread(p->id(), w.sara).empty());
}

// ---------------------------------------------------------------- Lost & Found
TEST(lost_found_open_to_claimed) {
    World w("lf");
    auto* lf = dynamic_cast<LostFoundPost*>(w.s->posts().publish(
        std::make_unique<LostFoundPost>(w.alice, "Left it in the library", "umbrella", "library", true)));
    CHECK(lf && lf->isOpen() && lf->kindName() == "LOST");
    CHECK(!w.s->posts().claim(lf->id(), w.bilal).ok());      // only the original poster
    CHECK(!w.s->posts().claim(lf->id(), w.admin).ok());
    CHECK(lf->isOpen());
    CHECK(w.s->posts().claim(lf->id(), w.alice).ok());
    CHECK(lf->isClaimed() && lf->kindName() == "LOST (claimed)");
    CHECK(!w.s->posts().claim(lf->id(), w.alice).ok());      // one-way: Claimed cannot be claimed or re-opened
    CHECK(lf->isClaimed());
    w.s->saveAll();
    Services again(w.dir);
    again.loadAll();
    auto* back = dynamic_cast<LostFoundPost*>(again.postRepo().find(lf->id()));
    CHECK(back && back->isClaimed());
}

// ---------------------------------------------------------------- Study group roles
TEST(group_roles_and_permissions) {
    World w("grp");
    GroupManager& gm = w.s->groups();
    CHECK(gm.create("Algo", "CS301", w.alice).ok());
    int gid = gm.all().front()->id();
    gm.join(gid, w.bilal);
    gm.join(gid, w.sara);
    Group* g = gm.find(gid);
    CHECK(g->roleOf(w.alice) == RoleType::Owner && g->roleOf(w.bilal) == RoleType::Member);
    CHECK(!gm.setModerator(gid, w.bilal, w.sara, true).ok());     // a member cannot promote
    CHECK(!gm.setModerator(gid, w.alice, w.alice, true).ok());    // owner is not "made" a moderator
    CHECK(gm.setModerator(gid, w.alice, w.bilal, true).ok());
    CHECK(g->roleOf(w.bilal) == RoleType::Moderator);
    CHECK(!gm.setModerator(gid, w.bilal, w.sara, true).ok());     // moderators cannot promote either
    gm.post(gid, w.sara, "hi all");
    CHECK(!gm.deleteMessage(gid, w.sara, 0).ok());                // members cannot delete messages
    CHECK(gm.deleteMessage(gid, w.bilal, 0).ok() && g->board().empty());
    CHECK(!gm.removeMember(gid, w.sara, w.bilal).ok());           // member cannot remove anyone
    CHECK(!gm.removeMember(gid, w.bilal, w.alice).ok());          // nobody removes the owner
    CHECK(gm.removeMember(gid, w.bilal, w.sara).ok());            // moderator removes a plain member
    CHECK(!g->isMember(w.sara));
    gm.join(gid, w.sara);
    gm.setModerator(gid, w.alice, w.sara, true);
    CHECK(!gm.removeMember(gid, w.bilal, w.sara).ok());           // moderator cannot remove a moderator
    CHECK(gm.removeMember(gid, w.alice, w.sara).ok());            // owner can
    CHECK(g->roleOf(w.sara) == RoleType::Member);                 // leaving clears the moderator role
    CHECK(GroupRole::of(RoleType::Owner).canCloseGroup() && !GroupRole::of(RoleType::Moderator).canCloseGroup());
}
TEST(group_roles_persist_and_old_files_load) {
    World w("grpio");
    GroupManager& gm = w.s->groups();
    gm.create("Algo", "CS301", w.alice);
    int gid = gm.all().front()->id();
    gm.join(gid, w.bilal);
    gm.setModerator(gid, w.alice, w.bilal, true);
    w.s->saveAll();
    Services again(w.dir);
    again.loadAll();
    CHECK(again.groups().find(gid)->roleOf(w.bilal) == RoleType::Moderator);

    // A record written before roles existed has no trailing moderator list.
    Group g("Old", "X", w.alice);
    std::ostringstream os(std::ios::binary);
    BinaryWriter bw(os);
    g.write(bw);
    std::string bytes = os.str();
    bytes.resize(bytes.size() - 4);                 // drop the (empty) moderator list: one int
    std::istringstream is(bytes, std::ios::binary);
    BinaryReader br(is);
    Group old;
    old.read(br);
    CHECK(br.good() && old.name() == "Old" && old.moderators().empty());
}

// ---------------------------------------------------------------- Persistence of filters and carousel
TEST(post_filters_persist_and_legacy_presets_load) {
    World w("fio");
    Post* p = w.post(w.alice);
    FilterStack st;
    st.add(FilterStack::makeFilter('g', 80)).add(FilterStack::makeFilter('u', 30));
    p->setFilters(st);
    Post* q = w.post(w.alice);
    q->setFilter(5);                                   // legacy preset number
    w.s->saveAll();
    Services again(w.dir);
    again.loadAll();
    CHECK(again.postRepo().find(p->id())->filters().spec() == "g80,u30");
    CHECK(again.postRepo().find(q->id())->filters().size() == 2);

    // a record from before filter stacks existed: no trailing spec
    PhotoPost old(w.alice, "old", "gen:3");
    old.setFilter(2);
    std::ostringstream os(std::ios::binary);
    BinaryWriter bw(os);
    old.write(bw);
    std::string bytes = os.str();
    std::string spec = old.filters().spec();
    bytes.resize(bytes.size() - 4 - spec.size());
    std::istringstream is(bytes, std::ios::binary);
    BinaryReader br(is);
    PhotoPost loaded;
    loaded.read(br);
    CHECK(br.good() && loaded.filter() == 2 && loaded.filters().has('t'));
}
TEST(carousel_limited_to_five) {
    std::vector<std::string> many;
    for (int i = 0; i < 9; ++i) many.push_back("gen:" + std::to_string(i));
    CarouselPost c(1, "x", many);
    CHECK(c.count() == 5 && c.imageCount() == 5);
    CHECK(!c.addImage("gen:99"));
    CHECK(c[4] == "gen:4" && c.imageAt(0) == "gen:0");
    bool threw = false;
    try { (void)c[5]; } catch (const std::out_of_range&) { threw = true; }
    CHECK(threw);
}

// ---------------------------------------------------------------- EventBus
struct Recorder : Listener {
    std::vector<std::string> seen;
    void onEvent(const Event& e) override { seen.push_back(e.text); }
};
TEST(event_bus_delivers_and_unsubscribes) {
    EventBus bus;
    Recorder a, b;
    bus.subscribe(&a);
    bus.subscribe(&b);
    bus.subscribe(&a);                       // duplicate subscription ignored
    CHECK(bus.listenerCount() == 2);
    bus.activity(1, "one");
    bus.unsubscribe(&b);
    bus.activity(1, "two");
    CHECK(a.seen.size() == 2 && b.seen.size() == 1);
}
TEST(activity_log_is_fed_by_the_bus) {
    World w("bus");
    size_t before = w.s->activity().forUser(w.alice).size();
    w.post(w.alice);
    w.s->comments().add(w.s->postRepo().items().back()->id(), w.bilal, 0, "hey");
    CHECK(w.s->activity().forUser(w.alice).size() > before);
    CHECK(w.s->eventCounter().count(EventType::Activity) > 0);
    Recorder r;
    w.s->events().subscribe(&r);             // a brand-new subscriber hears about existing actions without any manager change
    w.s->posts().toggleLike(w.s->postRepo().items().back()->id(), w.bilal);
    CHECK(!r.seen.empty());
    w.s->events().unsubscribe(&r);
}

int main() {
    for (auto& t : tests()) {
        int before = g_failed;
        std::printf("[ RUN  ] %s\n", t.name);
        t.fn();
        std::printf("[ %s ] %s\n", g_failed == before ? " OK " : "FAIL", t.name);
    }
    std::printf("\n%d checks, %d failed\n", g_checks, g_failed);
    return g_failed == 0 ? 0 : 1;
}

FASTagram - a campus photo-sharing desktop app
==============================================

C++17 and raylib. Everything runs on one computer; the data lives in the "data" folder
beside the program.

BUILD
  Needs CMake 3.16+, a C++17 compiler and (once) internet access if raylib is not installed.
      cmake -S . -B build
      cmake --build build
  Run build/fastagram (build/fastagram.exe on Windows). A fresh install creates sample accounts:
  alice, bilal, sara (private), drahmed (faculty), acm_fast (society), admin (moderator);
  password for all: password1 (change the admin password on a real installation). The admin account
  cannot be created from the sign-up form; the program creates it if it is missing.

FOLDERS (a layer may only include layers below it)
  src/core      Picture (Rule of Three), Filter (functors) and FilterStack, EventBus (Observer), Time, RollNumber, Theme, Session, Result, BinaryReader/Writer, PasswordHasher, TextUtil
  src/models    Account (Student, Faculty, Society, Bot, Admin), Likeable (shared by Post and Comment), Badge
                (FirstPost, CampusVoice, Popular, CrowdFavourite, Streak), GroupRole (Member, Moderator, Owner), Post (Photo, Text, Carousel, Poll, Notice, Event,
                LostFound, TimeCapsule), Comment, Message (Text, Share), Notification (Like, Comment,
                Follow, Mention, Message), Follow, Story, Group
  src/services  Repository<T> (binary files), managers (User, Post, Comment, Follow, Story, Message,
                Notification, Group), Listeners (activity log, moderation log, event counter), FeedService, Backup/Export services, StartupChecker, SampleData
  src/ui        Gfx/InputState/ImageCache (the only code that calls raylib), Screen, ScreenManager,
                widgets, post bodies, modals and the screens
  src/app       Application (window and main loop) and main()
  resources     fonts, icons and images (see CREDITS.txt)
  data          created at run time

FILES
  Binary (users.dat, posts.dat, comments.dat, messages.dat, follows.dat, stories.dat, notifications.dat,
  groups.dat): header "FTG1", version, record count, then one record per object: type tag, size, id, fields.
  Unknown or damaged records are skipped using the size, and saving writes a temporary file first and then
  renames it, so a crash cannot leave a half-written file.
  Text: config.txt, users_index.txt, tags.txt, activity.log, moderation.log, reports.txt, export_<name>.txt.

KEYBOARD
  Esc back   Ctrl+N new post   Ctrl+1..5 tabs   F5 refresh   Ctrl+D dark theme   F11 full screen   F1 help
  Drag a .png/.jpg/.bmp file onto the window while writing a post to attach it.

BONUS FEATURES AND LIBRARIES
  No library other than raylib is used.
  Passwords are never stored: each password gets a random salt and is hashed with SHA-256 repeated
  many times (src/core/PasswordHasher). Backups, export, study groups, the practice-partner bot,
  time capsules, calm mode, usage reminders, undo for deleted posts and scheduled posts are included.

OOP TECHNIQUES (where to look)
  Encapsulation, constructors, const functions: all models. Static members: Theme::instance, Session::instance,
  ImageCache::filterNames. Method chaining: Post::setX, ConfigFile::set. Deep copy: Post::clone, Account::clone.
  Rule of Three: Picture (destructor, deep copy constructor, copy assignment). Functors: Filter classes
  (grayscale, brightness, contrast, blur, tint) stacked in a FilterStack. Observer: EventBus and Listener.
  Operator overloading and friend operators: CarouselPost::operator[], Picture::operator==, Post (==, <, <<), Time (<<, -). Functors: FeedService sort objects.
  Composition: ListView owns its items. Aggregation: WidgetRef. Inheritance and polymorphism: Account, Post,
  Message, Notification, PostBody, Modal, Widget, Screen. Dynamic memory: unique_ptr in repositories and screens.

TESTING WITHOUT A WINDOW
  The UI talks to raylib only through src/ui/Gfx, InputState and ImageCache, so a stub of those raylib calls
  lets the whole interface run headless (used for our smoke test).

UNIT TESTS (no window needed)
  cmake --build build --target fastagram_tests && ./build/fastagram_tests
  Covers Picture copying, every filter and stacking, likes, badges, admin permissions, nested comments,
  Lost & Found claiming, group roles, file compatibility with older data and the event bus.

NOTES ON NEWER FEATURES
  Filters: tick filters when writing a photo or carousel post to stack them and drag the sliders (0-100 %,
  brightness/contrast/warm-cool -100..100). Older posts with a preset number still load.
  Comments: reply to any comment (threads nest to any depth); "Hide replies / View N replies" collapses them.
  Study groups: the owner can make moderators; moderators can delete board messages and remove members.
  Lost & Found: only the original poster can move a report from Open to Claimed.
  Tooltips appear when the mouse rests on an icon; the pointer becomes a hand on buttons and a text beam on fields.

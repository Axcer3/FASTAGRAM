#include "app/Application.h"

#include <algorithm>
#include <filesystem>

#include "core/Session.h"
#include "services/Services.h"
#include "ui/AppContext.h"
#include "ui/Gfx.h"
#include "ui/InputState.h"
#include "ui/ImageCache.h"
#include "ui/ScreenFactory.h"
#include "ui/ScreenManager.h"

namespace fs = std::filesystem;

namespace {
constexpr int kDefaultWidth = 480;
constexpr int kDefaultHeight = 820;
constexpr int kMinWidth = 360;
constexpr int kMinHeight = 640;
constexpr double kTickSeconds = 5.0;
}  // namespace

Application::Application(std::string programDir) : programDir_(std::move(programDir)) {}

std::string Application::findAsset(const std::string& relative) const {
    for (const char* base : {"", "../", "../../"}) {
        fs::path p = fs::path(programDir_) / base / relative;
        std::error_code ec;
        if (fs::exists(p, ec)) return p.lexically_normal().generic_string();
    }
    return "";
}

int Application::run() {
    // The data folder lives beside the program (D1).
    Services services((fs::path(programDir_) / "data").generic_string());
    std::vector<std::string> startupReport = services.startup().run();

    int width = std::max(kMinWidth, services.config().getInt("window.width", kDefaultWidth));
    int height = std::max(kMinHeight, services.config().getInt("window.height", kDefaultHeight));
    Gfx::createWindow(width, height, "FASTagram", kMinWidth, kMinHeight);
    Gfx::setWindowIcon();
    std::string font = findAsset("resources/fonts/FASTagram.ttf");
    if (!font.empty()) Gfx::loadFont(font);

    ScreenManager screens;
    AppContext ctx{services, screens, ""};
    InputState input;
    screens.setRoot(ScreenFactory::makeLogin(ctx));
    for (const auto& line : startupReport) screens.toast(line, ToastKind::Info);

    double sinceTick = 0;
    while (!Gfx::shouldClose()) {
        float dt = Gfx::dt();
        input.poll();

        // --- desktop shortcuts (T3) -------------------------------------------------
        bool loggedIn = Session::instance().loggedIn() && services.users().current() != nullptr;
        if (input.f11) Gfx::toggleFullscreen();
        if (input.f1) screens.confirm("Keyboard shortcuts",
                                      "Esc: back   Ctrl+N: new post   Ctrl+1..5: tabs   F5: refresh   Ctrl+D: dark theme   F11: full screen   F1: help",
                                      "Got it", false, [] {});
        if (loggedIn && !screens.modalOpen()) {
            if (input.f5) screens.refreshAll();
            if (input.ctrlN) screens.switchTab(2);
            if (input.ctrlDigit >= 1 && input.ctrlDigit <= 5) screens.switchTab(input.ctrlDigit - 1);
            if (input.ctrlD) {
                Account* me = services.users().current();
                me->setDarkTheme(!me->darkTheme());
                Theme::instance().setDark(me->darkTheme());
                services.users().save();
            }
        }

        // --- background work ----------------------------------------------------------
        sinceTick += dt;
        if (sinceTick >= kTickSeconds) {
            sinceTick = 0;
            if (loggedIn) {
                services.tick();
                screens.refreshAll();
            }
        }
        if (loggedIn) {
            services.usage().add(dt);
            int every = services.users().current()->reminderMinutes();
            if (services.usage().reminderDue(every))
                screens.toast("You have been here for " + std::to_string(services.usage().minutes()) + " minutes. Time for a break?",
                              ToastKind::Info);
        }

        // --- frame ---------------------------------------------------------------------
        Gfx::beginFrame(Theme::instance().surfaceAlt());
        screens.update(input, dt);
        screens.draw();
        Gfx::endFrame();
        input.endFrame();
    }

    // Remember the window size and save everything (T2, D1).
    if (!Gfx::isFullscreen()) {
        services.config().set("window.width", Gfx::width()).set("window.height", Gfx::height());
    }
    services.config().save();
    services.saveAll();
    ImageCache::instance().clear();
    Gfx::closeWindow();
    return 0;
}

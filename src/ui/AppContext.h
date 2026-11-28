#pragma once
#include <string>

#include "core/Session.h"
#include "services/Services.h"
#include "ui/Navigator.h"

// Handed to every screen and widget: the services (business logic) and the navigator (shell).
struct AppContext {
    Services& services;
    Navigator& nav;
    std::string newPostKind;   // set by "add story" shortcuts; read by the New Post tab

    int me() const { return Session::instance().userId(); }
    Account* meAccount() const { return services.users().current(); }
    bool calm() const {
        Account* a = meAccount();
        return a && a->calmMode();
    }
};

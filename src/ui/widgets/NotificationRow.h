#pragma once
#include <memory>

#include "ui/AppContext.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Widget.h"

// One notification. Tapping marks it read and opens its target (post, profile or chat);
// follow requests also get Accept / Decline buttons.
class NotificationRow : public Widget {
public:
    NotificationRow(AppContext& ctx, int notificationId);

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    Notification* note() const { return ctx_.services.notificationRepo().find(id_); }
    bool isRequest(const Notification& n) const;

    AppContext& ctx_;
    int id_;
    std::unique_ptr<Button> accept_, decline_;
};

#pragma once
#include <string>
#include <vector>

#include "ui/Screen.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/FilterEditor.h"
#include "ui/widgets/ImagePicker.h"
#include "ui/widgets/ListView.h"
#include "ui/widgets/PostPreview.h"
#include "ui/widgets/TextField.h"

// The "New post" tab (C1-C5, P1-P7, S1, X1-X6): one form that changes shape with the kind of post.
class CreatePostScreen : public Screen {
public:
    explicit CreatePostScreen(AppContext& ctx);

    std::string title() const override { return "New post"; }
    bool showBack() const override { return false; }
    void onEnter() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    void selectKind(const std::string& kind);
    void submit();
    bool finish(Post* post, const std::string& what);
    std::string cropIfNeeded(const std::string& ref);
    void resetForm();
    bool usesSchedule() const;

    ListView list_;
    std::vector<std::string> kinds_;
    std::string kind_ = "Photo";

    ChipGroup kindChips_, cropChips_, cropPos_, filterChips_, whenChips_, eventWhen_, capsuleWhen_, lostFound_;
    TextField caption_, venue_, audience_, item_, location_;
    std::vector<TextField> options_;
    FilterEditor filterEditor_;
    ImagePicker picker_;
    PostPreview preview_;
    Button textBackground_, publish_;
    bool urgent_ = false;
    int textSeed_ = 0;
};

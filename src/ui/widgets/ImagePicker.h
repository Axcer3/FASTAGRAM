#pragma once
#include <functional>
#include <string>
#include <vector>

#include "ui/AppContext.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/TextField.h"
#include "ui/widgets/Widget.h"

// Chooses pictures for a post (C1, C2): tap one of the 24 generated pictures, type the path
// of a PNG/JPG/BMP file, or drag a file onto the window. Tap a chosen picture to remove it.
class ImagePicker : public Widget {
public:
    ImagePicker(AppContext& ctx, std::size_t maxCount, std::function<void()> onChange);

    const std::vector<std::string>& selected() const { return selected_; }
    std::string first() const { return selected_.empty() ? "" : selected_.front(); }
    void clear() { selected_.clear(); }
    void setMax(std::size_t n);

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    static constexpr int kCols = 6;
    float cell() const;
    Rect stripRect() const;
    Rect thumbRect(int i) const;      // chosen picture i
    Rect galleryRect(int i) const;    // generated picture i
    Rect pathRect() const;
    void addRef(const std::string& ref);
    void addFile(const std::string& path);

    AppContext& ctx_;
    std::size_t max_;
    std::function<void()> onChange_;
    std::vector<std::string> selected_;
    TextField path_;
    Button add_;
};

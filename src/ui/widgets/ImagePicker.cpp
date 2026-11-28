#include "ui/widgets/ImagePicker.h"

#include <algorithm>

#include "ui/ImageCache.h"
#include "ui/Style.h"

namespace {
constexpr float kHeader = 24;
constexpr float kStrip = 72;
constexpr float kGap = 6;
}  // namespace

ImagePicker::ImagePicker(AppContext& ctx, std::size_t maxCount, std::function<void()> onChange)
    : ctx_(ctx), max_(maxCount), onChange_(std::move(onChange)), path_("Or type a file path (.png .jpg .bmp)"),
      add_("Add", [this] {
          addFile(path_.text());
          path_.clear();
      }, ButtonStyle::Secondary) {
    path_.setMaxLength(260);
    path_.setOnSubmit([this] {
        addFile(path_.text());
        path_.clear();
    });
}

void ImagePicker::setMax(std::size_t n) {
    max_ = n;
    while (selected_.size() > max_) selected_.pop_back();
}

float ImagePicker::cell() const { return (bounds_.w - 2 * Style::kPad - (kCols - 1) * kGap) / kCols; }

float ImagePicker::preferredHeight(float width) const {
    float c = (width - 2 * Style::kPad - (kCols - 1) * kGap) / kCols;
    int rows = (ImageCache::kGeneratedCount + kCols - 1) / kCols;
    return kHeader + kStrip + kGap + rows * (c + kGap) + Style::kFieldHeight + 16;
}

Rect ImagePicker::stripRect() const { return Rect{bounds_.x + Style::kPad, bounds_.y + kHeader, bounds_.w - 2 * Style::kPad, kStrip}; }

Rect ImagePicker::thumbRect(int i) const {
    Rect s = stripRect();
    float size = kStrip - 8;
    return Rect{s.x + static_cast<float>(i) * (size + kGap), s.y + 4, size, size};
}

Rect ImagePicker::galleryRect(int i) const {
    float c = cell();
    int row = i / kCols, col = i % kCols;
    return Rect{bounds_.x + Style::kPad + col * (c + kGap), bounds_.y + kHeader + kStrip + kGap + row * (c + kGap), c, c};
}

Rect ImagePicker::pathRect() const {
    float top = galleryRect(ImageCache::kGeneratedCount - 1).bottom() + 8;
    return Rect{bounds_.x + Style::kPad, top, bounds_.w - 2 * Style::kPad, Style::kFieldHeight};
}

void ImagePicker::addRef(const std::string& ref) {
    if (ref.empty()) return;
    if (max_ == 1) {
        selected_.assign(1, ref);
    } else if (selected_.size() < max_) {
        selected_.push_back(ref);
    } else {
        ctx_.nav.toast("You can add at most " + std::to_string(max_) + " pictures.", ToastKind::Error);
        return;
    }
    if (onChange_) onChange_();
}

void ImagePicker::addFile(const std::string& path) {
    if (path.empty()) return;
    std::string ref = ctx_.services.importImage(path);
    if (ref.empty()) {
        ctx_.nav.toast("Could not use that file. Use an existing .png, .jpg or .bmp.", ToastKind::Error);
        return;
    }
    addRef(ref);
}

void ImagePicker::update(InputState& in) {
    for (const auto& f : in.dropped) addFile(f);
    in.dropped.clear();

    for (int i = static_cast<int>(selected_.size()) - 1; i >= 0; --i)
        if (in.clickIn(thumbRect(i))) {
            selected_.erase(selected_.begin() + i);
            if (onChange_) onChange_();
            return;
        }
    for (int i = 0; i < ImageCache::kGeneratedCount; ++i)
        if (in.clickIn(galleryRect(i))) {
            addRef("gen:" + std::to_string(i));
            return;
        }
    Rect p = pathRect();
    path_.setBounds(Rect{p.x, p.y, p.w - 72, p.h});
    add_.setBounds(Rect{p.right() - 64, p.y, 64, p.h});
    path_.update(in);
    add_.update(in);
}

void ImagePicker::draw() const {
    Theme& t = Theme::instance();
    std::string head = max_ == 1 ? "Picture" : "Pictures (" + std::to_string(selected_.size()) + "/" + std::to_string(max_) + ")";
    Gfx::text(head, bounds_.x + Style::kPad, bounds_.y + 2, Style::kFont, t.text(), true);
    Rect s = stripRect();
    Gfx::fillRound(s, Style::kRadius, t.surfaceAlt());
    if (selected_.empty()) {
        Gfx::textIn(s, "Pick a picture below, or drop a file here", Style::kFontSmall, t.subtext(), Align::Center);
    }
    for (std::size_t i = 0; i < selected_.size(); ++i) {
        Rect r = thumbRect(static_cast<int>(i));
        Gfx::picture(selected_[i], r);
        Gfx::circle(r.right() - 8, r.y + 8, 8, Theme::withAlpha(Rgba{0, 0, 0, 255}, 170));
        Gfx::icon(Icon::Close, Rect{r.right() - 14, r.y + 2, 12, 12}, Rgba{255, 255, 255, 255}, 1.5f);
    }
    for (int i = 0; i < ImageCache::kGeneratedCount; ++i) {
        Rect r = galleryRect(i);
        Gfx::picture("gen:" + std::to_string(i), r);
        if (std::find(selected_.begin(), selected_.end(), "gen:" + std::to_string(i)) != selected_.end())
            Gfx::outlineRound(r, 3, 3, t.accent());
    }
    path_.draw();
    add_.draw();
}

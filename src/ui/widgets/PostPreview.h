#pragma once
#include <string>

#include "core/Filter.h"
#include "ui/widgets/Widget.h"

// Live preview of a picture post while it is being composed: the picture with the chosen
// filter and crop shape, and the caption under it (C3, C4).
class PostPreview : public Widget {
public:
    PostPreview& setImage(const std::string& ref) { image_ = ref; return *this; }
    PostPreview& setFilters(const FilterStack& f) { filters_ = f; return *this; }
    PostPreview& setAspect(int a) { aspect_ = a; return *this; }   // 0 = as is (square), 1 square, 2 portrait, 3 wide
    PostPreview& setCaption(const std::string& c) { caption_ = c; return *this; }

    float preferredHeight(float width) const override;
    void draw() const override;

private:
    float pictureHeight(float width) const;
    std::string image_, caption_;
    FilterStack filters_;
    int aspect_ = 0;
};

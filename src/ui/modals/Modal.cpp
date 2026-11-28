#include "ui/modals/Modal.h"

#include <algorithm>

#include "ui/Gfx.h"

void Modal::drawBackdrop() {
    Gfx::fillRect(Rect{0, 0, static_cast<float>(Gfx::width()), static_cast<float>(Gfx::height())}, Rgba{0, 0, 0, 140});
}

Rect Modal::centredCard(const Rect& column, float height) {
    float w = std::min(column.w - 32, 400.f);
    return Rect{column.cx() - w / 2, (static_cast<float>(Gfx::height()) - height) / 2, w, height};
}

#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/Filter.h"
#include "ui/Rect.h"

// Loads pictures (files or generated "gen:<n>" artwork) into GPU textures on
// demand and keeps them for reuse. Only this class and Gfx talk to raylib's image API.
class ImageCache {
public:
    static ImageCache& instance();

    static const std::vector<std::string>& filterNames();   // quick presets; index = FilterStack::fromPreset()
    static const std::vector<std::string>& aspectNames();   // crop shapes: Square, Portrait, Wide
    static constexpr int kGeneratedCount = 24;

    // Draws the picture "cover" style (centre-cropped to fill dst). Returns false if it could not be loaded.
    // The filters are applied (in order) to the pixels before they are uploaded, then the result is cached.
    bool draw(const std::string& ref, const FilterStack& filters, const Rect& dst);
    bool available(const std::string& ref);
    bool size(const std::string& ref, int& w, int& h);

    // Crops a picture file to the chosen aspect and writes a new PNG. offset in [-1, 1] slides the crop window.
    bool exportCropped(const std::string& src, const std::string& dst, int aspect, float offset);

    void evict(const std::string& ref);
    void clear();
    ~ImageCache();

private:
    ImageCache();
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

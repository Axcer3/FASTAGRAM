#pragma once
#include <string>
#include <vector>

#include "core/Time.h"
#include "models/Entity.h"

// A picture that disappears after 24 hours unless saved to a profile highlight (R5, S1-S4).
class Story : public Entity {
public:
    static constexpr long long kLifetimeSeconds = 24 * 3600;

    Story() = default;
    Story(int authorId, const std::string& image, const std::string& caption);

    int typeTag() const override;

    int authorId() const { return authorId_; }
    const std::string& image() const { return image_; }
    const std::string& caption() const { return caption_; }
    const Time& createdAt() const { return createdAt_; }
    const std::vector<int>& viewers() const { return viewers_; }

    bool isHighlight() const { return !highlightTitle_.empty(); }
    const std::string& highlightTitle() const { return highlightTitle_; }
    void setHighlightTitle(const std::string& t) { highlightTitle_ = t; }

    bool isActive(const Time& now) const;                 // not expired, or kept as highlight
    bool markViewed(int userId);                          // false for author / repeat views
    bool seenBy(int userId) const;

    void write(BinaryWriter& out) const override;
    void read(BinaryReader& in) override;

private:
    int authorId_ = 0;
    std::string image_;
    std::string caption_;
    Time createdAt_;
    std::vector<int> viewers_;
    std::string highlightTitle_;
};

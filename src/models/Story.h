#pragma once
#include <string>
#include <vector>
#include "core/Time.h"
#include "models/Entity.h"
using namespace std;

class Story : public Entity {
public:
    static constexpr long long kLifetimeSeconds = 24 * 3600;

    Story() = default;
    Story(int authorId, const string& image, const string& caption);

    int typeTag() const override;

    int authorId() const { return authorId_; }
    const string& image() const { return image_; }
    const string& caption() const { return caption_; }
    const Time& createdAt() const { return createdAt_; }
    const vector<int>& viewers() const { return viewers_; }

    bool isHighlight() const { return !highlightTitle_.empty(); }
    const string& highlightTitle() const { return highlightTitle_; }
    void setHighlightTitle(const string& t) { highlightTitle_ = t; }

    bool isActive(const Time& now) const;
    bool markViewed(int userId);
    bool seenBy(int userId) const;

    void write(BinaryWriter& out) const override;
    void read(BinaryReader& in) override;

private:
    int authorId_ = 0;
    string image_;
    string caption_;
    Time createdAt_;
    vector<int> viewers_;
    string highlightTitle_;
};   
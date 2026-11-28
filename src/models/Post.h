#pragma once
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "core/Time.h"
#include "core/Filter.h"
#include "models/Likeable.h"

enum class PostKind { Photo, Text, Carousel, Poll, Notice, Event, LostFound, TimeCapsule };

// Abstract post. Each concrete kind decides how it is described, which images
// it carries and when it may be seen; the feed only ever talks to Post*.
class Post : public Likeable {
public:
    Post() = default;
    Post(int authorId, const std::string& caption);

    // --- polymorphic behaviour -------------------------------------------------
    virtual PostKind kind() const = 0;
    virtual std::string kindName() const = 0;
    virtual std::vector<std::string> images() const { return {}; }
    virtual std::size_t imageCount() const { return images().size(); }   // pictures this post owns
    virtual std::string imageAt(std::size_t i) const { return images().at(i); }  // one picture by position
    virtual std::string preview() const;                   // short text for grids / notifications
    virtual std::string detailLine() const { return ""; }  // venue, audience, item ...
    virtual bool visibleTo(int viewerId, const Time& now) const;  // kind-specific extra rule
    virtual std::unique_ptr<Post> clone() const = 0;       // deep copy

    // --- common data -----------------------------------------------------------
    int authorId() const { return authorId_; }
    const std::string& caption() const { return caption_; }
    const Time& createdAt() const { return createdAt_; }
    const Time& editedAt() const { return editedAt_; }
    bool edited() const { return editedAt_.isSet(); }
    bool archived() const { return archived_; }
    bool pinned() const { return pinned_; }
    bool draft() const { return draft_; }
    const Time& scheduledAt() const { return scheduledAt_; }
    int filter() const { return filter_; }                    // legacy preset number (0 = none)
    const FilterStack& filters() const { return filters_; }   // the stack that is really applied

    // Chainable setters: post->setFilter(2).setDraft(false)
    Post& setCaption(const std::string& c) { caption_ = c; return *this; }
    Post& setArchived(bool v) { archived_ = v; return *this; }
    Post& setPinned(bool v) { pinned_ = v; return *this; }
    Post& setDraft(bool v) { draft_ = v; return *this; }
    Post& setScheduledAt(const Time& t) { scheduledAt_ = t; return *this; }
    Post& setFilter(int f) { filter_ = f < 0 ? 0 : f; filters_ = FilterStack::fromPreset(filter_); return *this; }
    Post& setFilters(const FilterStack& f) { filters_ = f; filter_ = 0; return *this; }
    Post& setCreatedAt(const Time& t) { createdAt_ = t; return *this; }
    void edit(const std::string& newCaption);  // also stamps editedAt

    // A post is public once it is neither a draft nor scheduled for later.
    bool isPublished(const Time& now) const;

    // --- likes: inherited from Likeable (toggleLike, likedBy, likeCount, likes) ---

    // --- derived text ----------------------------------------------------------
    std::vector<std::string> hashtags() const;
    std::vector<std::string> mentions() const;

    // --- operators -------------------------------------------------------------
    bool operator==(const Post& o) const { return id_ == o.id_; }
    bool operator<(const Post& o) const { return createdAt_ < o.createdAt_; }  // older < newer
    friend std::ostream& operator<<(std::ostream& os, const Post& p);

    // --- storage ---------------------------------------------------------------
    void write(BinaryWriter& out) const final;
    void read(BinaryReader& in) final;

protected:
    virtual void writeExtra(BinaryWriter&) const {}
    virtual void readExtra(BinaryReader&) {}

private:
    int authorId_ = 0;
    std::string caption_;
    Time createdAt_;
    Time editedAt_;
    bool archived_ = false;
    bool pinned_ = false;
    bool draft_ = false;
    Time scheduledAt_;
    int filter_ = 0;
    FilterStack filters_;
};

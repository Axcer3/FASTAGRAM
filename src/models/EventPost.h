#pragma once
#include "models/Post.h"

// A campus event with a venue and start time; people mark themselves as going (X3).
class EventPost : public Post {
public:
    EventPost() = default;
    EventPost(int authorId, const std::string& title, const std::string& venue, const Time& startsAt)
        : Post(authorId, title), venue_(venue), startsAt_(startsAt) {}

    PostKind kind() const override { return PostKind::Event; }
    std::string kindName() const override { return "Event"; }
    std::string detailLine() const override { return venue_ + "  |  " + startsAt_.format(); }
    std::unique_ptr<Post> clone() const override { return std::make_unique<EventPost>(*this); }
    int typeTag() const override;

    const std::string& venue() const { return venue_; }
    const Time& startsAt() const { return startsAt_; }
    bool isOver(const Time& now) const { return startsAt_ < now; }

    bool toggleGoing(int userId);
    bool isGoing(int userId) const;
    int goingCount() const { return static_cast<int>(going_.size()); }
    void removeAttendee(int userId);

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string venue_;
    Time startsAt_;
    std::vector<int> going_;
};

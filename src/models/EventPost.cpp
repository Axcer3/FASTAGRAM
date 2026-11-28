#include "models/EventPost.h"

#include <algorithm>

#include "core/TypeTag.h"

int EventPost::typeTag() const { return TypeTag::EventPost; }

bool EventPost::toggleGoing(int userId) {
    auto it = std::find(going_.begin(), going_.end(), userId);
    if (it != going_.end()) {
        going_.erase(it);
        return false;
    }
    going_.push_back(userId);
    return true;
}

bool EventPost::isGoing(int userId) const {
    return std::find(going_.begin(), going_.end(), userId) != going_.end();
}

void EventPost::removeAttendee(int userId) {
    going_.erase(std::remove(going_.begin(), going_.end(), userId), going_.end());
}

void EventPost::writeExtra(BinaryWriter& out) const {
    out.writeString(venue_).writeTime(startsAt_).writeInts(going_);
}

void EventPost::readExtra(BinaryReader& in) {
    venue_ = in.readString();
    startsAt_ = in.readTime();
    going_ = in.readInts();
}

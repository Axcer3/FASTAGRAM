#include "models/PollPost.h"

#include "core/TypeTag.h"

int PollPost::typeTag() const { return TypeTag::PollPost; }

bool PollPost::vote(int userId, int option) {
    if (option < 0 || option >= static_cast<int>(options_.size())) return false;
    for (std::size_t i = 0; i < voters_.size(); ++i)
        if (voters_[i] == userId) {
            choices_[i] = option;
            return true;
        }
    voters_.push_back(userId);
    choices_.push_back(option);
    return true;
}

int PollPost::choiceOf(int userId) const {
    for (std::size_t i = 0; i < voters_.size(); ++i)
        if (voters_[i] == userId) return choices_[i];
    return -1;
}

int PollPost::votesFor(int option) const {
    int n = 0;
    for (int c : choices_)
        if (c == option) ++n;
    return n;
}

bool PollPost::removeVotesBy(int userId) {
    for (std::size_t i = 0; i < voters_.size(); ++i)
        if (voters_[i] == userId) {
            voters_.erase(voters_.begin() + static_cast<long>(i));
            choices_.erase(choices_.begin() + static_cast<long>(i));
            return true;
        }
    return false;
}

void PollPost::writeExtra(BinaryWriter& out) const {
    out.writeStrings(options_).writeInts(voters_).writeInts(choices_);
}

void PollPost::readExtra(BinaryReader& in) {
    options_ = in.readStrings();
    voters_ = in.readInts();
    choices_ = in.readInts();
    if (voters_.size() != choices_.size()) {
        voters_.clear();
        choices_.clear();
    }
}

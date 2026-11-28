#pragma once
#include "models/Post.h"

// A question (the caption) with two to four options; one vote per person.
class PollPost : public Post {
public:
    PollPost() = default;
    PollPost(int authorId, const std::string& question, const std::vector<std::string>& options)
        : Post(authorId, question), options_(options) {}

    PostKind kind() const override { return PostKind::Poll; }
    std::string kindName() const override { return "Poll"; }
    std::string detailLine() const override { return std::to_string(totalVotes()) + " votes"; }
    std::unique_ptr<Post> clone() const override { return std::make_unique<PollPost>(*this); }
    int typeTag() const override;

    const std::vector<std::string>& options() const { return options_; }
    bool vote(int userId, int option);   // replaces the user's earlier vote; false if option invalid
    int choiceOf(int userId) const;      // -1 when the user has not voted
    int votesFor(int option) const;
    int totalVotes() const { return static_cast<int>(voters_.size()); }
    bool removeVotesBy(int userId);      // used when an account is deleted

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::vector<std::string> options_;
    std::vector<int> voters_;   // parallel to choices_
    std::vector<int> choices_;
};

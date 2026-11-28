#pragma once
#include <memory>

#include "models/Account.h"
#include "models/Comment.h"
#include "models/Follow.h"
#include "models/Group.h"
#include "models/Message.h"
#include "models/Notification.h"
#include "models/Post.h"
#include "models/Story.h"

// Creates an empty object of the concrete class named by a stored type tag.
// Returns nullptr for tags it does not know.
class ModelFactory {
public:
    static std::unique_ptr<Account> makeAccount(int tag);
    static std::unique_ptr<Post> makePost(int tag);
    static std::unique_ptr<Comment> makeComment(int tag);
    static std::unique_ptr<Message> makeMessage(int tag);
    static std::unique_ptr<Notification> makeNotification(int tag);
    static std::unique_ptr<Follow> makeFollow(int tag);
    static std::unique_ptr<Story> makeStory(int tag);
    static std::unique_ptr<Group> makeGroup(int tag);
};

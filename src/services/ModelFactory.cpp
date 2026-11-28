#include "services/ModelFactory.h"

#include "core/TypeTag.h"
#include "models/AdminAccount.h"
#include "models/BotAccount.h"
#include "models/CarouselPost.h"
#include "models/CommentNotification.h"
#include "models/EventPost.h"
#include "models/FacultyAccount.h"
#include "models/FollowNotification.h"
#include "models/LikeNotification.h"
#include "models/LostFoundPost.h"
#include "models/MentionNotification.h"
#include "models/MessageNotification.h"
#include "models/NoticePost.h"
#include "models/PhotoPost.h"
#include "models/PollPost.h"
#include "models/ShareMessage.h"
#include "models/SocietyAccount.h"
#include "models/StudentAccount.h"
#include "models/TextMessage.h"
#include "models/TextPost.h"
#include "models/TimeCapsulePost.h"

std::unique_ptr<Account> ModelFactory::makeAccount(int tag) {
    switch (tag) {
        case TypeTag::StudentAccount: return std::make_unique<StudentAccount>();
        case TypeTag::FacultyAccount: return std::make_unique<FacultyAccount>();
        case TypeTag::SocietyAccount: return std::make_unique<SocietyAccount>();
        case TypeTag::BotAccount: return std::make_unique<BotAccount>();
        case TypeTag::AdminAccount: return std::make_unique<AdminAccount>();
    }
    return nullptr;
}

std::unique_ptr<Post> ModelFactory::makePost(int tag) {
    switch (tag) {
        case TypeTag::PhotoPost: return std::make_unique<PhotoPost>();
        case TypeTag::TextPost: return std::make_unique<TextPost>();
        case TypeTag::CarouselPost: return std::make_unique<CarouselPost>();
        case TypeTag::PollPost: return std::make_unique<PollPost>();
        case TypeTag::NoticePost: return std::make_unique<NoticePost>();
        case TypeTag::EventPost: return std::make_unique<EventPost>();
        case TypeTag::LostFoundPost: return std::make_unique<LostFoundPost>();
        case TypeTag::TimeCapsulePost: return std::make_unique<TimeCapsulePost>();
    }
    return nullptr;
}

std::unique_ptr<Comment> ModelFactory::makeComment(int tag) {
    return tag == TypeTag::Comment ? std::make_unique<Comment>() : nullptr;
}

std::unique_ptr<Message> ModelFactory::makeMessage(int tag) {
    switch (tag) {
        case TypeTag::TextMessage: return std::make_unique<TextMessage>();
        case TypeTag::ShareMessage: return std::make_unique<ShareMessage>();
    }
    return nullptr;
}

std::unique_ptr<Notification> ModelFactory::makeNotification(int tag) {
    switch (tag) {
        case TypeTag::LikeNotification: return std::make_unique<LikeNotification>();
        case TypeTag::CommentNotification: return std::make_unique<CommentNotification>();
        case TypeTag::FollowNotification: return std::make_unique<FollowNotification>();
        case TypeTag::MentionNotification: return std::make_unique<MentionNotification>();
        case TypeTag::MessageNotification: return std::make_unique<MessageNotification>();
    }
    return nullptr;
}

std::unique_ptr<Follow> ModelFactory::makeFollow(int tag) {
    return tag == TypeTag::Follow ? std::make_unique<Follow>() : nullptr;
}

std::unique_ptr<Story> ModelFactory::makeStory(int tag) {
    return tag == TypeTag::Story ? std::make_unique<Story>() : nullptr;
}

std::unique_ptr<Group> ModelFactory::makeGroup(int tag) {
    return tag == TypeTag::Group ? std::make_unique<Group>() : nullptr;
}

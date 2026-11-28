#include "models/GroupRole.h"

const GroupRole& GroupRole::of(RoleType t) {
    static const MemberRole member;
    static const ModeratorRole moderator;
    static const OwnerRole owner;
    switch (t) {
        case RoleType::Owner: return owner;
        case RoleType::Moderator: return moderator;
        default: return member;
    }
}

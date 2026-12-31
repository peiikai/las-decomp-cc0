// Creating the player of an event, and the actors that take part in it. Names are guesses.
#include <stdexcept>
#include "event/EventSystem.h"

namespace event {

// 0x080d580 _ZN5event11EventPlayer6createERKN3ore10StringViewES4_
// NON_MATCHING 0x080caa0 _ZNSt3__110shared_ptrIN5event11EventPlayerEEC2IS2_EEPT_NS_9enable_ifIXsr14is_convertibleIS6_PS2_EE5valueENS3_5__natEE4typeE: 62 words
std::shared_ptr<EventPlayer> EventPlayer::create(const ore::StringView& entry, const ore::StringView& name) {
    try {
        return std::shared_ptr<EventPlayer>(new EventPlayer(entry, name));
    } catch (const std::runtime_error&) {
        return nullptr;
    }
}

// NON_MATCHING 0x081aac0 _ZNK5event11EventPlayer13isParticipantERKNSt3__110shared_ptrI5ActorEE: 88 words
bool EventPlayer::isParticipant(const std::shared_ptr<Actor>& actor) const {
    auto it = mParticipants.find(actor.get());
    if (it == mParticipants.end()) return false;
    return it->second.mActor.lock() == actor;
}

}  // namespace event

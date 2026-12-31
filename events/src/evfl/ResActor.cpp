// From open-ead/EventFlow (no license stated), adapted.
// level: O3
#include <algorithm>
#include <evfl/ResActor.h>
#include <ore/ResEndian.h>
#include <ore/ResMetaData.h>

namespace evfl {

// 0x109df90 _ZN4evfl12ActorBinding8RegisterEPKNS_9ResActionE
void ActorBinding::Register(const ResAction* action) {
    if (std::find_if(m_actions.begin(), m_actions.end(), [name = ore::StringRef(*action->name.Get())](const Action& it) {
            return name == *it.res_action->name.Get();
        }) != m_actions.end())
        return;

    Action entry;
    entry.res_action = action;
    m_actions.emplace_back(entry);
}

// 0x109e220 _ZN3ore12DynArrayListIN4evfl12ActorBinding5QueryEE12emplace_backIJRS3_EEES6_DpOT_
// 0x109e140 _ZN4evfl12ActorBinding8RegisterEPKNS_8ResQueryE
void ActorBinding::Register(const ResQuery* query) {
    if (std::find_if(m_queries.begin(), m_queries.end(), [name = ore::StringRef(*query->name.Get())](const Query& it) {
            return name == *it.res_query->name.Get();
        }) != m_queries.end())
        return;

    Query entry;
    entry.res_query = query;
    m_queries.emplace_back(entry);
}

ActorBinding::Action* ActorBinding::GetAction(const ore::StringRef& name) {
    return std::find_if(m_actions.begin(), m_actions.end(), [name](const Action& action) {
        return name == *action.res_action->name.Get();
    });
}

ActorBinding::Query* ActorBinding::GetQuery(const ore::StringRef& name) {
    return std::find_if(m_queries.begin(), m_queries.end(), [name](const Query& query) {
        return name == *query.res_query->name.Get();
    });
}

// 0x109e300 _ZNK4evfl12ActorBinding8GetQueryERKN3ore11TStringViewIcEE
const ActorBinding::Query* ActorBinding::GetQuery(const ore::StringRef& name) const {
    return std::find_if(m_queries.begin(), m_queries.end(), [name](const Query& query) {
        return name == *query.res_query->name.Get();
    });
}

// Of the headers:
// 0x109a270 _ZN3ore5ArrayIN4evfl12ActorBindingEE16DestructElementsEv
// 0x109e3c0 _ZN4evfl9ActBinder7Builder5BuildEPS0_PN3ore9AllocatorENS3_9IterRangeIPKNS_8ResActorEEE
bool ActBinder::Builder::Build(evfl::ActBinder* binder, ore::Allocator* allocator,
                               ore::IterRange<const ResActor*> actors) {
    binder->m_event_used_actor_count = 0;
    binder->m_allocator = allocator;
    binder->m_bindings.ConstructElements(actors.size(), allocator);

    auto it = actors.begin();
    for (int i = 0; i < actors.size(); ++i) {
        auto& binding = binder->m_bindings[i];
        binding.m_actor = it;
        binding.m_actions.Init(binder->m_allocator);
        binding.m_queries.Init(binder->m_allocator);
        ++it;
    }

    return true;
}

const ore::Array<ActorBinding>* ActBinder::GetUsedResActors() const {
    return &m_bindings;
}

void SwapEndian(ore::ResEndian* endian, ResActor* actor) {
    using ore::SwapEndian;
    if (endian->is_serializing) {
        if (auto* params = actor->params.ToPtr(endian->base))
            SwapEndian(endian, params);
        SwapEndian(&actor->num_actions);
        SwapEndian(&actor->num_queries);
        SwapEndian(&actor->entry_point_idx);
    } else {
        SwapEndian(&actor->num_actions);
        SwapEndian(&actor->num_queries);
        SwapEndian(&actor->entry_point_idx);
        if (auto* params = actor->params.ToPtr(endian->base))
            SwapEndian(endian, params);
    }
}

}  // namespace evfl

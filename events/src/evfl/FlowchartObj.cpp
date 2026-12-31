// From open-ead/EventFlow (no license stated), adapted.
// level: O3
#include <algorithm>
#include <evfl/Flowchart.h>
#include <evfl/ResActor.h>
#include <evfl/ResFlowchart.h>
#include <ore/Allocator.h>
#include <ore/Array.h>
#include <ore/BitUtils.h>
#include <ore/IterRange.h>
#include <ore/ResMetaData.h>
#include <ore/Types.h>

namespace evfl {

namespace {

// 0x109f140 _ZN4evfl9ActBinder13RegisterQueryEiPKNS_8ResQueryE
// 0x109e730 _ZN4evfl12_GLOBAL__N_116RegisterBindingsEPNS_12FlowchartObjEPN3ore8BitArrayEi
void RegisterBindings(FlowchartObj* obj, ore::BitArray* visited_events, int event_idx) {
    const ResActor* actors = obj->GetFlowchart()->actors.Get();
    const ResEvent* events = obj->GetFlowchart()->events.Get();

    while (event_idx != 0xffff && !visited_events->Test(event_idx)) {
        visited_events->Set(event_idx);
        const ResEvent& event = events[event_idx];
        const auto event_type = event.type;

        switch (event_type.mValue) {
        case ResEvent::EventType::kAction:
            if (actors[event.actor_idx].argument_name.Get()->empty()) {
                auto* action = actors[event.actor_idx].actions.Get() + event.actor_action_idx;
                obj->GetActBinder().RegisterAction(event.actor_idx, action);
            }
            break;
        case ResEvent::EventType::kSwitch:
            if (actors[event.actor_idx].argument_name.Get()->empty()) {
                auto* query = actors[event.actor_idx].queries.Get() + event.actor_query_idx;
                obj->GetActBinder().RegisterQuery(event.actor_idx, query);
            }
            break;
        default:
            break;
        }

        // Process the next event.

        switch (event_type) {
        case ResEvent::EventType::kAction:
        case ResEvent::EventType::kJoin:
        case ResEvent::EventType::kSubFlow:
            event_idx = event.next_event_idx;
            break;
        case ResEvent::EventType::kSwitch: {
            ore::Array<const ResCase> cases{event.cases.Get(), event.num_cases};
            std::for_each(cases.begin(), cases.end(), [&](const ResCase& case_) {
                RegisterBindings(obj, visited_events, case_.event_idx);
            });
            return;
        }
        case ResEvent::EventType::kFork: {
            ore::Array<const u16> forks{event.fork_event_indices.Get(), event.num_forks};
            std::for_each(forks.begin(), forks.end(),
                          [&](u16 fork) { RegisterBindings(obj, visited_events, fork); });
            event_idx = event.join_event_idx;
            break;
        }
        }
    }
}

struct ActorArgumentInfo {
    bool operator==(const ActorArgumentInfo& rhs) const {
        return entry_point_idx == rhs.entry_point_idx && flowchart == rhs.flowchart &&
               rhs.GetActorArgumentName() == GetActorArgumentName();
    }
    bool operator!=(const ActorArgumentInfo& rhs) const { return !(*this == rhs); }

    const ore::StringRef& GetActorArgumentName() const { return actor_argument_name; }

    const ResActor* FindActor() const;

    const ResFlowchart* flowchart;
    int entry_point_idx;
    ore::StringRef actor_argument_name;
};

// 0x109f0a0 _ZNK4evfl12_GLOBAL__N_117ActorArgumentInfo9FindActorEv
const ResActor* ActorArgumentInfo::FindActor() const {
    ore::Array<const ResActor> actors{flowchart->actors.Get(), flowchart->num_actors};
    for (const auto& actor : actors) {
        if (actor.argument_name.Get()->empty())
            continue;
        if (actor.entry_point_idx != entry_point_idx)
            continue;
        if (actor_argument_name != *actor.argument_name.Get())
            continue;
        return &actor;
    }
    return nullptr;
}

// 0x109eab0 _ZN4evfl12_GLOBAL__N_128RegisterBindingsForArgumentsERNS_9ActBinderEiRKN3ore9IterRangeIPKPKNS_12ResFlowchartEEERNS3_13ArrayListBaseINS0_17ActorArgumentInfoEEERKSE_
void RegisterBindingsForArguments(ActBinder& binder, int actor_idx,
                                  const ore::IterRange<const ResFlowchart* const*>& flowcharts,
                                  ore::ArrayListBase<ActorArgumentInfo>& processed,
                                  const ActorArgumentInfo& entry) {
    if (std::find(processed.begin(), processed.end(), entry) != processed.end())
        return;

    processed.emplace_back(entry);

    if (auto* actor = entry.FindActor()) {
        ore::Array<const ResAction> actions{actor->actions.Get(), actor->num_actions};
        for (const auto& action : actions)
            binder.RegisterAction(actor_idx, &action);

        ore::Array<const ResQuery> queries{actor->queries.Get(), actor->num_queries};
        for (const auto& query : queries)
            binder.RegisterQuery(actor_idx, &query);
    }

    const auto& entry_point = entry.flowchart->entry_points.Get()[entry.entry_point_idx];
    ore::Array<const u16> sub_flow_event_indices{entry_point.sub_flow_event_indices.Get(),
                                                 entry_point.num_sub_flow_event_indices};
    for (auto sub_flow_event_idx : sub_flow_event_indices) {
        const auto& event = entry.flowchart->events.Get()[sub_flow_event_idx];
        const ore::StringRef sub_flow_flowchart = event.GetSubFlowFlowchart();
        const ore::StringRef sub_flow_entry_point = event.GetSubFlowEntryPoint();

        auto* params = event.params.Get();
        if (!params)
            continue;

        for (int i = 0; i < params->num_items; ++i) {
            auto* param = (&params->value.container + i)->Get();
            if (param->type != ore::ResMetaData::DataType::kArgument)
                continue;
            if (entry.GetActorArgumentName() != *param->value.str.Get())
                continue;

            const ResFlowchart* flowchart = entry.flowchart;
            if (!sub_flow_flowchart.empty()) {
                flowchart =
                    *std::find_if(flowcharts.begin(), flowcharts.end(), [=](const ResFlowchart* f) {
                        return sub_flow_flowchart == *f->name.Get();
                    });
            }

            const auto entry_point_idx =
                flowchart->entry_point_names.Get()->FindIndex(sub_flow_entry_point);
            const auto actor_argument_name = params->dictionary.Get()->GetEntries()[1 + i].GetKey();

            ActorArgumentInfo arg;
            arg.flowchart = flowchart;
            arg.entry_point_idx = entry_point_idx;
            arg.actor_argument_name = actor_argument_name;
            RegisterBindingsForArguments(binder, actor_idx, flowcharts, processed, arg);
        }
    }

    processed.pop_back();
}

// 0x109e960 _ZZN4evfl12_GLOBAL__N_135RegisterBindingsForActorIdentifiersEPNS_12FlowchartObjEN3ore9IterRangeIPKPKNS_12ResFlowchartEEEiENK3$_3clES7_
// 0x109e9d0 _ZZN4evfl12_GLOBAL__N_135RegisterBindingsForActorIdentifiersEPNS_12FlowchartObjEN3ore9IterRangeIPKPKNS_12ResFlowchartEEEiENK3$_4clERKNS_8ResActorE
void RegisterBindingsForActorIdentifiers(FlowchartObj* obj,
                                         ore::IterRange<const ResFlowchart* const*> flowcharts,
                                         int entry_point_idx) {
    auto* flowchart = obj->GetFlowchart();
    const auto& entry_point = flowchart->entry_points.Get()[entry_point_idx];

    ore::IterRange<const u16*> sub_flow_event_indices{entry_point.sub_flow_event_indices.Get(),
                                                      entry_point.num_sub_flow_event_indices};
    const ResEvent* events = flowchart->events.Get();
    ore::IterRange<const ResActor*> actors{flowchart->actors.Get(), flowchart->num_actors};

    for (auto sub_flow_event_idx : sub_flow_event_indices) {
        const auto& event = events[sub_flow_event_idx];

        auto* params = event.params.Get();
        if (!params)
            continue;

        const ore::StringRef sub_flow_flowchart = event.GetSubFlowFlowchart();
        const ore::StringRef sub_flow_entry_point = event.GetSubFlowEntryPoint();
        const ResFlowchart* arg_flowchart = flowchart;
        if (!sub_flow_flowchart.empty()) {
            arg_flowchart =
                *std::find_if(flowcharts.begin(), flowcharts.end(), [=](const ResFlowchart* f) {
                    return sub_flow_flowchart == *f->name.Get();
                });
        }

        for (int i = 0; i < params->num_items; ++i) {
            auto* param = (&params->value.container + i)->Get();
            if (param->type != ore::ResMetaData::DataType::kActorIdentifier)
                continue;

            const ore::StringRef param_name =
                params->dictionary.Get()->GetEntries()[1 + i].GetKey();
            const ore::StringRef name = *param->value.actor.name.Get();
            const ore::StringRef sub_name = *param->value.actor.sub_name.Get();
            auto* actor = std::find_if(actors.begin(), actors.end(), [=](const ResActor& a) {
                return name == *a.name.Get() && sub_name == *a.secondary_name.Get();
            });
            const int actor_idx = std::distance(actors.begin(), actor);
            const int arg_entry_point_idx =
                arg_flowchart->entry_point_names.Get()->FindIndex(sub_flow_entry_point);

            ore::FixedArrayList<ActorArgumentInfo, 64> processed;
            ActorArgumentInfo arg;
            arg.flowchart = arg_flowchart;
            arg.entry_point_idx = arg_entry_point_idx;
            arg.actor_argument_name = param_name;
            RegisterBindingsForArguments(obj->GetActBinder(), actor_idx, flowcharts, processed,
                                         arg);
        }
    }
}

}  // namespace

bool FlowchartObj::Builder::Build(FlowchartObj* obj, ore::Allocator* allocator,
                                  ore::IterRange<const ResFlowchart* const*> flowcharts) {
    obj->m_flowchart = m_flowchart;
    m_act_binder_builder.Build(&obj->GetActBinder(), allocator,
                               {m_flowchart->actors.Get(), m_flowchart->num_actors});

    const int num_events = m_flowchart->num_events;
    ore::BitArray visited_events{allocator, num_events};

    auto* entry_points = obj->m_flowchart->entry_points.Get();
    auto entry_point_it = m_entry_points_mask->BeginTest();
    const auto entry_point_end = m_entry_points_mask->EndTest();
    while (entry_point_it != entry_point_end) {
        RegisterBindings(obj, &visited_events, entry_points[*entry_point_it].main_event_idx);
        RegisterBindingsForActorIdentifiers(obj, flowcharts, *entry_point_it);
        obj->GetActBinder().SetIsUsed();
        ++entry_point_it;
    }

    visited_events.FreeBuffer(allocator);
    return true;
}

}  // namespace evfl

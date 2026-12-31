// From open-ead/EventFlow (no license stated), adapted.
#pragma once

#include <evfl/Action.h>
#include <evfl/EvflAllocator.h>
#include <evfl/Param.h>
#include <evfl/ResActor.h>
#include <evfl/ResFlowchart.h>
#include <ore/Array.h>
#include <ore/Buffer.h>
#include <ore/EnumUtil.h>
#include <ore/IntrusiveList.h>
#include <ore/IterRange.h>
#include <ore/StringView.h>
#include <ore/Types.h>

namespace ore {
class Allocator;
class BitArray;
}  // namespace ore

namespace evfl {

class MetaDataPack;
struct ResEntryPoint;
struct ResEvent;
struct ResFlowchart;
class VariablePack;

ORE_ENUM(SubFlowCallbackType, kEnter, kLeave)


class FlowchartObj {
public:
    class Builder {
    public:
        Builder(const ResFlowchart* flowchart, ore::BitArray* visited_entry_points)
            : m_flowchart(flowchart), m_entry_points_mask(visited_entry_points) {}

        bool Build(FlowchartObj* obj, ore::Allocator* allocator,
                   ore::IterRange<const ResFlowchart* const*> flowcharts);

    private:
        const ResFlowchart* m_flowchart{};
        ore::BitArray* m_entry_points_mask{};
        ActBinder::Builder m_act_binder_builder{};
    };

#ifdef MATCHING_HACK_NX_CLANG
    [[gnu::always_inline]]
#endif
    ~FlowchartObj() = default;

    const ResFlowchart* GetFlowchart() const { return m_flowchart; }
    const ActBinder& GetActBinder() const { return m_act_binder; }
    ActBinder& GetActBinder() { return m_act_binder; }

private:
    const ResFlowchart* m_flowchart{};
    ActBinder m_act_binder;
};

class FlowchartContextNode {
public:
    ORE_ENUM(State, kInvalid, kFree, kNotInvoked, kInvoked, kDone, kWaiting)


    FlowchartContextNode() { Reset(); }

    bool IsInvalidOrFree() const { return m_state == State::kInvalid || m_state == State::kFree; }
    FlowchartObj* GetObj() const { return m_obj; }
    VariablePack* GetVariablePack() const { return m_variable_pack; }
    int GetNodeCounter() const { return m_node_counter; }
    u16 GetEventIdx() const { return m_event_idx; }
    u16 GetNextNodeIdx() const { return m_next_node_idx; }
    State::Type GetState() const { return m_state; }

    void Reset() {
        m_node_counter = -1;
        m_obj = nullptr;
        m_event_idx = -1;
        m_next_node_idx = -1;
        m_idx = -1;
        m_state = State::kInvalid;
        m_variable_pack = nullptr;
        m_owns_variable_pack = false;
    }

private:
    friend class ActionDoneHandler;
    friend class FlowchartContext;

    FlowchartObj* m_obj;
    VariablePack* m_variable_pack;
    int m_node_counter;
    u16 m_event_idx;
    u16 m_next_node_idx;
    u16 m_idx;
    ore::SizedEnum<State::Type, u8> m_state;
    bool m_owns_variable_pack;
};

static_assert(sizeof(FlowchartContextNode) == 0x20, "size");

class FlowchartContext {
public:
    class Builder {
    public:
        using FlowchartRange = ore::IterRange<const ResFlowchart* const*>;
        ORE_ENUM(BuildResultType, kSuccess, kInvalidOperation, kResFlowchartNotFound, kEntryPointNotFound)

        struct BuildResult {
            BuildResultType::Type result;
            /// Indicates which flowchart was required yet couldn't be found.
            ore::StringRef missing_flowchart_name{};
            /// Indicates which entry point was required yet couldn't be found.
            ore::StringRef missing_entry_point_name{};
        };

        Builder() = default;
        explicit Builder(FlowchartRange flowcharts, int flowchart_idx = 0)
            : m_flowcharts(flowcharts), m_flowchart_idx(flowchart_idx) {}

        bool SetEntryPoint(const ore::StringRef& flowchart_name,
                           const ore::StringRef& entry_point_name);
        bool SetEntryPoint(BuildResult* result, const ore::StringRef& flowchart_name,
                           const ore::StringRef& entry_point_name);

        bool Build(FlowchartContext* context, AllocateArg allocate_arg);
        bool Build(BuildResult* result, FlowchartContext* context, AllocateArg allocate_arg);

    private:
        bool BuildImpl(BuildResult* result, FlowchartRange flowcharts, FlowchartContext* context,
                       AllocateArg allocate_arg, ore::Buffer flowchart_obj_buffer);

        FlowchartRange m_flowcharts{};
        int m_flowchart_idx = 0;
        int m_entry_point_idx = -1;
    };

    FlowchartContext();
    ~FlowchartContext() {
        Dispose();
        m_objs.DestructElements();
    }

    FlowchartContext(const FlowchartContext&) = delete;
    auto operator=(const FlowchartContext&) = delete;

    void Start(MetaDataPack* pack);
    int AllocNode();
    void AllocVariablePack(FlowchartContextNode& node, const ResEntryPoint& entry_point);
    void ProcessContext();
    FlowchartObj* FindFlowchartObj(ore::StringRef name);
    const FlowchartObj* FindFlowchartObj(ore::StringRef name) const;
    void UnbindAll();
    void Clear();
    void FreeVariablePack(FlowchartContextNode& node);
    void CopyVariablePack(FlowchartContextNode& src, FlowchartContextNode& dst);
    bool ProcessContextNode(int node_idx);
    ActorBinding* TrackBackArgumentActor(int node_idx, const ore::StringRef& name);
    bool IsUsing(const ResFlowchart* flowchart) const;
    bool IsPlaying(const ResFlowchart* flowchart) const;
    const ore::Array<ActorBinding>* GetUsedResActors(ore::StringRef flowchart_name) const;


    FlowchartContextNode& GetNode(int idx) { return m_nodes[idx]; }
    const FlowchartContextNode& GetNode(int idx) const { return m_nodes[idx]; }
    // Our names; the original has no such functions.
    int GetNodeCount() const { return m_num_allocated_nodes; }
    bool IsActive() const { return m_obj_idx != -1 && m_active_entry_point_idx != -1 && m_num_allocated_nodes != 0; }

    MetaDataPack* GetMetaDataPack() const { return m_metadata_pack; }
    ore::Array<FlowchartObj>& GetObjs() { return m_objs; }
    const ore::Array<FlowchartObj>& GetObjs() const { return m_objs; }

private:
    void Dispose() {
        m_obj_idx = -1;
        m_active_entry_point_idx = -1;
        m_metadata_pack = nullptr;
        m_objs.Clear(&m_allocator);
        for (auto& node : m_nodes)
            FreeVariablePack(node);
        m_nodes.Reset();
    }

    void UpdateNodeCounter(int node_idx) {
        auto& node = GetNode(node_idx);
        node.m_node_counter = ++s_GlobalCounter;
    }

    void CallSubFlowCallback(const ResFlowchart* flowchart, const ResEvent* event,
                             SubFlowCallbackType::Type type) {
        if (m_on_sub_flow_callback)
            m_on_sub_flow_callback(this, flowchart, event, type);
    }

    static int s_GlobalCounter;

    EvflAllocator m_allocator;
    ore::Array<FlowchartObj> m_objs;
    ore::DynArrayList<FlowchartContextNode> m_nodes;
    ore::IntrusiveList<ActionDoneHandler> m_handlers;
    void (*m_on_sub_flow_callback)(FlowchartContext* context, const ResFlowchart* flowchart,
                                   const ResEvent* event, SubFlowCallbackType::Type type) = nullptr;
    MetaDataPack* m_metadata_pack = nullptr;
    void* _78 = nullptr;
    int m_next_node_idx = 0;
    int m_num_allocated_nodes = 0;
    int m_obj_idx = -1;
    int m_active_entry_point_idx = -1;
    bool m_is_processing = false;
    u8 _91 = 0;
};

// The game has the constructors inline.
inline ParamAccessor::ParamAccessor(const ore::ResMetaData* metadata) : m_metadata(metadata) {}

inline ParamAccessor::ParamAccessor(const FlowchartContext* context, int node_idx)
    : m_context(context), m_node_idx(node_idx) {
    m_node_counter = context->GetNode(node_idx).GetNodeCounter();
}

inline ActionDoneHandler::ActionDoneHandler(FlowchartObj* obj, FlowchartContext* context, int node_idx)
    : m_context(context) {
    m_node_idx = node_idx;
    m_obj = obj;
    m_node_counter = context->GetNode(node_idx).GetNodeCounter();
}

// Inline in the game: runFlow 0x1090b10 contains all of these.
inline void FlowchartContext::FreeVariablePack(FlowchartContextNode& node) {
    if (node.m_variable_pack && node.m_owns_variable_pack)
        m_allocator.DeleteAndNull(node.m_variable_pack);

    node.m_variable_pack = nullptr;
    node.m_owns_variable_pack = false;
}

inline void FlowchartContext::AllocVariablePack(FlowchartContextNode& node,
                                                const ResEntryPoint& entry_point) {
    FreeVariablePack(node);

    if (entry_point.num_variable_defs != 0) {
        auto* pack = m_allocator.New<VariablePack>();
        pack->Init(m_allocator.GetArg(), &entry_point);
        node.m_variable_pack = pack;
        node.m_owns_variable_pack = true;
    }
}

inline void FlowchartContext::ProcessContext() {
    if (m_is_processing) {
        _91 = 1;
    } else {
        m_is_processing = true;
        do {
            _91 = 0;
            for (int i = 0, n = m_nodes.size(); i < n; ++i) {
                if (!m_nodes[i].IsInvalidOrFree())
                    _91 = (ProcessContextNode(i) | (_91 != 0)) & 1;
            }
        } while (_91);
        m_is_processing = false;
    }
}

__attribute__((always_inline)) inline void FlowchartContext::Start(MetaDataPack* pack) {
    auto& obj = m_objs[m_obj_idx];
    const auto& entry_point = obj.GetFlowchart()->entry_points.Get()[m_active_entry_point_idx];

    const auto main_event_idx = entry_point.main_event_idx;
    if (main_event_idx == 0xffff)
        return;

    m_metadata_pack = pack;

    const int node_idx = AllocNode();
    auto& node = m_nodes[node_idx];
    node.m_obj = &obj;
    node.m_event_idx = main_event_idx;
    node.m_next_node_idx = -1;
    node.m_idx = node_idx;
    node.m_state = FlowchartContextNode::State::kNotInvoked;
    AllocVariablePack(node, entry_point);

    ProcessContext();
}

}  // namespace evfl

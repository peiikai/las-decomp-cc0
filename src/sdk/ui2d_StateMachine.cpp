// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the state machines of a layout while they run. All names here are guesses.
#include "sdk/base.h"
#include "sdk/ui2d.h"
#include <string.h>
#include <arm_neon.h>
#include <math.h>
extern "C" size_t strnlen(const char* text, size_t limit);
namespace nn { namespace util { extern const float FloatPi; } }
namespace nn { namespace ui2d {
// 0x117d340 _ZN2nn4ui2d11TrackBinder10InitializeEPNS0_6LayoutERKNS_4util13IntrusiveListINS0_5TrackELi0EEE
void TrackBinder::Initialize(Layout* newLayout, const util::IntrusiveList<Track, 0>& tracks) {
    layout = newLayout;
    if (!tracks.size()) return; {
    Group* made = Layout::NewObj<Group>(); group = made;
    for (auto it = tracks.begin(); it != tracks.end(); ++it) { Pane* pane = newLayout->rootPane->FindPaneByName(it->name, true); group->AppendPane(pane); }
    animation = CreateAnimation();
    }
}

// 0x117d400 _ZN2nn4ui2d11TrackBinder8FinalizeEv
void TrackBinder::Finalize() {
    if (animation) { layout->DeleteAnimTransform(animation); animation = nullptr; }
    Layout::DeleteObj(group);
    group = nullptr; layout = nullptr;
}

// 0x117d460 _ZN2nn4ui2d11TrackBinder15ReleaseResourceEv
void* TrackBinder::ReleaseResource() {
    if (animation) { animation->UnbindAll(); animation->ClearResource(); }
    void* old = resource;
    resource = nullptr;
    return old;
}

// 0x117d4b0 _ZN2nn4ui2d11TrackBinder15CreateAnimationEv
AnimTransformBasic* TrackBinder::CreateAnimation() {
    PartLayout* parts = DynamicCast<PartLayout>(layout);
    if (parts) return parts->CreateAnimator<PartAnimator>();
    return parts->CreateAnimator<PlainAnimator>();                         // a mistake of the original: the pointer is null here
}

// 0x117d620 _ZN2nn4ui2d5Layer13ApplyMaterialEPNS0_8MaterialEPKNS0_5TrackEPKNS0_11TrackValuesEi
__attribute__((noinline)) void Layer::ApplyMaterial(Material* material, const Track* track, const TrackValues* values, int item) {
    const int count = track->items[item].count;
    for (int i = 0; i < count; ++i) {
        const float* to = values->items[item].values;
        material->SetElement(track->items[item].data[i], to[i]);
    }
}

struct ExtensionValues { UNKNOWN(0, 0x18); float values[4]; };
// 0x117d790 _ZN2nn4ui2d5Layer5ApplyEPKNS0_5TrackEPKNS0_11TrackValuesE
void Layer::Apply(const Track* track, const TrackValues* values) {
    switch (track->type) {
    case 0: {
        Pane* target = layout->rootPane->FindPaneByName(track->name, true);
        switch (track->items[0].signature) {
        case 'APLF':
            for (int i = 0, count = track->items[0].count; i < count; ++i) { const float* list = values->items[0].values; target->SetTransformElement(track->items[0].data[i], list[i]); }
            break;
        case 'CCLF':
            for (int i = 0, count = track->items[0].count; i < count; ++i) { const float* list = values->items[0].values; static_cast<TextBox*>(target)->SetElement(track->items[0].data[i], list[i]); }
            break;
        case 'CVLF':
            for (int i = 0, count = track->items[0].count; i < count; ++i) {
                const float value = Limit(values->items[0].values[i] + 0.5f, 0.0f, 255.0f);
                target->SetVertexColorElement(track->items[0].data[i], static_cast<u8>(static_cast<int>(value)));
            }
            break;
        case 'IVLF':
            for (int i = 0, count = track->items[0].count; i < count; ++i) { const float value = values->items[0].values[i]; target->visible = value != 0.0f; }
            break;
        case 'SPLF':
            for (int i = 0, count = track->items[0].count; i < count; ++i) {
                
                const float* list = values->items[0].values; const u8 element = track->items[0].data[i]; const float value = list[i];

                if (void* data = target->FindExtension(6)) static_cast<ExtensionValues*>(data)->values[element + 1] = value;
            }
            break;
        case 'TMLF':
            for (int i = 0, count = track->items[0].count; i < count; ++i) {
                
                const float* list = values->items[0].values; const u8 element = track->items[0].data[i]; const float value = list[i];

                if (void* data = target->FindExtension(3)) static_cast<ExtensionValues*>(data)->values[element] = value;
            }
            break;
        }
        break;
    }
    case 1: {
        Material* material = layout->rootPane->FindMaterialByName(track->name, true);
        switch (track->items[0].signature) {
        case 'CMLF':
            ApplyMaterial(material, track, values, 0);
            break;
        case 'STLF': {
            const int count = track->items[0].count;
            if (count > 0 && track->index < material->texSrtCount)
                for (int i = 0; i < count; ++i) { const float* list = values->items[0].values; material->SetTexSrtElement(track->index, track->items[0].data[i], list[i]); }
            break;
        }
        }
        break;
    }
    case 4: {
        Pane* target = layout->rootPane->FindPaneByName(track->name, true);
        StateMachine* machine = StateMachine::Get(target) ? StateMachine::Get(target) : StateMachine::Get(layout->rootPane);
        if (!machine) break;
        if (track->items[0].signature != 'MSPF') break;
        const int count = track->items[0].count;
        for (int i = 0; i < count; ++i) {
            const float* list = values->items[0].values;
            const char (*names)[0x20] = static_cast<const char (*)[0x20]>(track->p30);
            const char* variable = nullptr;
            switch (i) { case 0: variable = names[0]; break; case 1: variable = names[1]; break; case 2: variable = names[2]; break; case 3: variable = names[3]; break; }
            if (variable && strnlen(variable, 0x20)) machine->SetVariable(variable, list[i]);
        }
        break;
    }
    }
}

// 0x117dd10 _ZN2nn4ui2d12StateMachine11SetVariableEPKcf
void StateMachine::SetVariable(const char* variable, float value) {
    if (!variables.Get(variable)) return;
    const float previous = variables.GetValue(variable);
    if (!variables.SetValue(variable, value)) return;
    const float now = variables.GetValue(variable);
    if (listener) listener->OnChange(name, variable, previous, now);
}

// 0x117de20 _ZN2nn4ui2d5Layer8SetStateEPNS0_5StateE
void Layer::SetState(State* to) {
    int index = 0;
    for (auto it = tracks.begin(); it != tracks.end(); ++it, ++index) Apply(&*it, to->values.Get(index));
}

// 0x117dec0 _ZN2nn4ui2d11VariableSet10InitializeEPNS0_8VariableEPKcifff
void VariableSet::Initialize(Variable* variable, const char* name, int kind, float initial, float minimum, float maximum) {
    util::Strlcpy(variable->name, name, 25);
    variable->kind = kind; variable->value = 0.0f; variable->p44 = 0;
    variable->initial = initial; variable->minimum = minimum; variable->maximum = maximum;
}

// 0x117e2b0 _ZN2nn4ui2d11VariableSet8FinalizeEv
void VariableSet::Finalize() {
    for (auto it = variables.begin(); it != variables.end();) {
        Variable* variable = &*it; ++it;
        for (auto at = variable->observers.begin(); at != variable->observers.end();) {
            Variable::Observer* observer = &*at; ++at;
            if (observer->panes) Layout::FreeMemory(observer->panes);
            observer->panes = nullptr;
            it->observers.erase(it->observers.iterator_to(*observer));   // the list of the next variable, as in the game
            Layout::FreeMemory(observer);
        }
        variables.erase(variables.iterator_to(*variable));
        Layout::FreeMemory(variable);
    }
    machine = nullptr; pool = nullptr;
}

inline Pane* VariableSet::FindPane(const char* name) const { return machine->layout->rootPane->FindPaneByName(name, true); }
inline Variable* VariableSet::Create(const char* name, float initial, float minimum, float maximum) {
    Variable* variable = Layout::NewObj<Variable>();
    Initialize(variable, name, 1, initial, minimum, maximum);
    if (variable->value != variable->initial) variable->value = variable->initial;
    variables.push_back(*variable);
    return variable;
}
inline Variable* VariableSet::CreateUnique(const char* name, float initial, float minimum, float maximum) {
    if (Get(name)) return nullptr;
    return Create(name, initial, minimum, maximum);
}
// OPEN 0x117e3a0 _ZN2nn4ui2d11VariableSet3AddEPKNS0_11ResVariableE: three words: order of two loads in the loop over the panes
bool VariableSet::Add(const ResVariable* resource) {
    Variable* variable = CreateUnique(resource->name, resource->initial, resource->minimum, resource->maximum);
    if (!variable) return false;
    for (int i = 0; i < resource->targetCount; ++i) {
        const ResVariableTarget& target = resource->targets[i];
        Variable::Observer* observer = Layout::NewObj<Variable::Observer>();
        observer->changed = false; observer->state = 0; observer->resource = &target;
        if (target.paneCount != 0) {
            Layout* const& layout = machine->layout;
            observer->panes = Layout::NewArray<Pane*>(target.paneCount);
            for (int k = 0; k < target.paneCount; ++k) observer->panes[k] = FindPane(target.paneNames[k]);
        } else {
            observer->panes = nullptr;
        }
        observer->count = target.paneCount;
        variable->observers.push_back(*observer);
    }
    return true;
}

// 0x117e5d0 _ZNK2nn4ui2d11VariableSet4FindEPKc
Variable* VariableSet::Find(const char* name) const { return Get(name); }
// 0x117e630 _ZN2nn4ui2d11VariableSet14NotifyVariableEPNS0_8Variable8ObserverEff
void VariableSet::NotifyVariable(Variable::Observer* observer, float previous, float value) { observer->Notify(previous, value); }
// 0x117e650 _ZN2nn4ui2d11VariableSet12FindForWriteEPKc
Variable* VariableSet::FindForWrite(const char* name) { return Get(name); }
// 0x117e6b0 _ZN2nn4ui2d11VariableSet12NotifyLayersEPKcPNS0_8VariableE
void VariableSet::NotifyLayers(const char* name, Variable* variable) { pool->Send(7, name, variable, nullptr, 1); }

// 0x117e720 _ZN2nn4ui2d14MachineControl7RequestEPKvPKcS5_
void MachineControl::Request(const void* value, const char* a, const char* b) { if (machine) machine->pool.Send(6, a, b, value, 0); }

// 0x117e790 _ZN2nn4ui2d14MachineControl6DecideEPKci
void MachineControl::Decide(const char* pane, int kind) {
    if (kind != 1) return;
    if (!machine || !machine->current) return;
    const int index = machine->FindCandidate(pane);
    if (index == -1) return;
    machine->SetVariable("ScreenDecideIndex", index);
    machine->pool.Send(11);
}

// 0x117e890 _ZN2nn4ui2d14MachineControl13OnValueChangeEPKcff
void MachineControl::OnValueChange(const char* pane, float previous, float value) {
    StateMachine* own = machine;
    if (!own) return;
    for (int i = 0; i < own->userCount; ++i) {
        const char* variable = own->GetUser(i)->variable; const char* part = own->GetUser(i)->part;
        StateMachine* target = own;
        if (strcmp(part, "body") != 0) {
            Parts* parts = own->layout->FindPartsPaneByName(part);
            if (!parts) continue;
            target = StateMachine::Get(parts->layout->rootPane);
            if (!target) continue;
        }
        target->SetVariable(variable, value);
    }
}

// OPEN 0x117e990 _ZN2nn4ui2d11VariableSet8SetValueEPKcf: four words: the constant 7 of the event is loaded earlier in the game
bool VariableSet::SetValue(const char* name, float value) {
    Variable* variable = Get(name);
    ClampValue(&value, variable->minimum, variable->maximum);
    const float previous = variable->value;
    if (value != previous) {
        variable->value = value;
        NotifyLayers2(variable);
        for (auto it = variable->observers.begin(); it != variable->observers.end(); ++it) it->Notify(previous, value);
        return true;
    }
    return false;
}

// 0x117eab0 _ZN2nn4ui2d10SolveCurveEPKNS0_8CurveKeyEf
inline bool IsInside(float t) { return t >= 0.0f && t <= 1.0f; }
float SolveCurve(const CurveKey* key, float x) {                           // the place t of a Bezier curve with the position x
    
    const float x1 = key->x1, x2 = key->x2;
    const float c = 3.0f * x1, e = 3.0f * x2;
    const float a = c - e + 1.0f, b = -6.0f * x1 + 0.0f + e, d = 0.0f - x;
    const float p = b / a, q = c / a, r = d / a;
    const float Q = (p * p - 3.0f * q) / 9.0f;
    const float R = (2.0f * p * p * p - 9.0f * p * q + 27.0f * r) / 54.0f;
    const float Q3 = Q * Q * Q, D = R * R - Q3;
    float result = x;
    if (D > 0.0f) {
        const float sign = __builtin_signbit(R) ? 1.0f : -1.0f;
        const float root = sqrtf(D);
        const float A = powf(fabsf(R) + root, 1.0f / 3.0f);
        return sign * (A + Q / A) - p / 3.0f;
    } else {
        const float angle = acosf(R * (1.0f / sqrtf(Q3)));
        const float root = sqrtf(Q), offset = p / 3.0f, scale = -2.0f * root;
        float t = scale * cosf(angle / 3.0f) - offset;
        if (IsInside(t)) result = t;
        else {
            t = scale * cosf((angle + 2.0f * util::FloatPi) / 3.0f) - offset;
            if (IsInside(t)) result = t;
            else {
                t = scale * cosf((angle + 4.0f * util::FloatPi) / 3.0f) - offset;
                if (!IsInside(t)) return x;
                result = t;
            }
        }
    }
    return result;
}

// OPEN 0x117ecb0 _ZNK2nn4ui2d5Curve8EvaluateEf: only the place of the stack frame: the game makes it after the test of the count
float Curve::Evaluate(float position) const {
    const size_t size = count;
    const long last = size - 1;
    if (size <= 1) return value;
    const CurveKey* key = keys;
    float t = 0.0f;
    if (key->position >= position) {
    } else if (keys[last].position <= position) {
        key = &keys[size + (keys[last].last ? -1 : -2)];
        t = 1.0f;
    } else {
        for (long i = 0; i < last; ++i) {
            const CurveKey* next = &keys[i + 1]; key = &keys[i];
            const float to = next->position, from = key->position;
            if (to > position && from <= position) {
                const float s = SolveCurve(key, Limit((position - key->position) / (next->position - key->position), 0.0f, 1.0f)), rest = 1.0f - s;
                const float w1 = 3.0f * s * rest * rest, w2 = 3.0f * s * s * rest, w3 = s * s * s;
                t = w1 * key->y1 + w2 * key->y2 + w3;
                break;
            }
        }
    }
    return key ? key->start + (key->end - key->start) * t : 0.0f;
}

namespace {
inline float Sum(float32x2_t v) { return vget_lane_f32(vpadd_f32(v, v), 0); }
inline float DistanceSquaredFromLine(float32x2_t line, float32x2_t to, float32x2_t b, float32x2_t p) {
    const float32x2_t product = vmul_f32(line, to), square = vmul_f32(line, line);
    const float length = Sum(square), dot = Sum(product);
    if (dot <= 0.0f) return Sum(vmul_f32(to, to));
    if (dot > length) { const float32x2_t rest = vsub_f32(b, p); return Sum(vmul_f32(rest, rest)); }
    const float32x2_t sign = { 1.0f, -1.0f };
    const float cross = Sum(vmul_f32(vmul_f32(line, vrev64_f32(to)), sign));
    return cross * cross / length;
}
inline float DistanceSquared(float32x2_t a, float32x2_t b, float32x2_t p) { return DistanceSquaredFromLine(vsub_f32(b, a), vsub_f32(p, a), b, p); }     // of a point from a line segment
inline float Larger(float a, float b) { return a < b ? b : a; }
inline float32x2_t Middle(float32x2_t a, float32x2_t b) { const float32x2_t r = { (a[0] + b[0]) * 0.5f, (a[1] + b[1]) * 0.5f }; return r; }
inline int CountBits(u32 x) {
    x = x - (x >> 1 & 0x55555555); x = (x & 0x33333333) + (x >> 2 & 0x33333333); x = (x + (x >> 4)) & 0x0f0f0f0f;
    x += x >> 8; x += x >> 16;
    return x & 0x3f;
}
inline int CountLeadingZeros(int x) { x |= x >> 1; x |= x >> 2; x |= x >> 4; x |= x >> 8; x |= x >> 16; return CountBits(~x); }
}
// 0x117edf0 _ZN2nn4ui2d18GetSegmentCountMaxEPK13__Float32x2_tf
int GetSegmentCountMax(const float32x2_t* points, float tolerance) {       // how often a Bezier curve must be cut, a power of two
    const float32x2_t line = vsub_f32(points[3], points[0]);
    const float distance = sqrtf(Larger(DistanceSquaredFromLine(line, vsub_f32(points[1], points[0]), points[3], points[1]),
                                        DistanceSquaredFromLine(line, vsub_f32(points[2], points[0]), points[3], points[2])));
    if (distance <= tolerance) return 1;
    float count = ceilf(sqrtf(distance / tolerance));
    ClampValue(&count, 1.0f, 1024.0f);
    return 1 << (32 - CountLeadingZeros(static_cast<int>(count) - 1));
}

// 0x117efa0 _ZN2nn4ui2d11SplitBezierEPK13__Float32x2_tS3_S3_S3_PPS1_jf
int SplitBezier(const float32x2_t* p0, const float32x2_t* p1, const float32x2_t* p2, const float32x2_t* p3, float32x2_t** out, u32 count, float tolerance) {
    const float32x2_t end = *p3;
    if (count < 2 || (DistanceSquared(*p0, end, *p1) < tolerance && DistanceSquared(*p0, end, *p2) < tolerance)) {
        
        vst1_lane_f32(reinterpret_cast<float*>(*out), *p3, 0); vst1_lane_f32(reinterpret_cast<float*>(*out) + 1, *p3, 1);
        ++*out;
        return 1;
    }
    float32x2_t a[3] = { Middle(*p0, *p1), Middle(*p1, *p2), Middle(*p2, end) };
    float32x2_t b[2] = { Middle(a[0], a[1]), Middle(a[1], a[2]) };
    float32x2_t c = Middle(b[0], b[1]);
    const int first = SplitBezier(p0, &a[0], &b[0], &c, out, count / 2, tolerance);
    return first + SplitBezier(&c, &b[1], &a[2], p3, out, count / 2, tolerance);
}

// 0x117f200 _ZN2nn4ui2d13CurvePosition3SetEff
struct CurvePosition { virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28(); virtual void V30(); virtual void V38(); virtual void V40(); virtual void V48(); virtual void V50(); virtual void V58();
    virtual int GetDirection() const; void Set(float a, float b); float first, second; };
void CurvePosition::Set(float a, float b) {
    switch (GetDirection()) { case 0: first = a; second = b; break; case 1: first = 1.0f - b; second = 1.0f - a; break; }
}
} }

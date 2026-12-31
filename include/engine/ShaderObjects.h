#pragma once
// Wrappers around the shaders of nn::g3d, and the factories that create them. A shading model stands for a whole shader
// with its options; a selector picks the variation of it that fits one shape. All names are ours; the option names are in
// the game's data.
#include "actor/TypeInfo.h"
#include "engine/Heap.h"
#include "engine/UniformBlock.h"

namespace engine {

class ShaderArchive;
class ShaderShape;

// Creates an object in the graphics heap.
template <class T> T* createInHeap() {
    Graphics& graphics = Graphics::instance();
    graphics.mHeap->setGroup(0);
    return new (graphics.mHeap->alloc(sizeof(T), 8)) T();
}
template <class T> void destroyInHeap(T* p) {
    p->~T();
    deallocate(p);
}

class ShadingModel {        // vtable 0x1c458c0, size 0x70
public:
    ShadingModel() {}
    ROOT_TYPE(ShadingModel)
    virtual ~ShadingModel();
    virtual void initialize(ShaderArchive* archive);        // 0xff3880
    virtual bool update(int frame);                         // 0xff3d10
    void setOption(int option, int value);      // 0xff3ea0

    // Space for the choices of all options.
    void allocateOptions(const char* const* names, int count) {
        mOptionNames = names;
        mOptionCount = count;
        mOptions = Ints(allocateInts(count), &destroyOptions);
        mChoices = Ints(allocateInts(count), &destroyChoices);
    }

    using Ints = std::unique_ptr<int, void (*)(int*)>;
    static int* allocateInts(int count) {
        Graphics& graphics = Graphics::instance();
        graphics.mHeap->setGroup(0);
        return static_cast<int*>(graphics.mHeap->alloc(count * sizeof(int), 8));
    }
    static void destroyOptions(int* p);     // 0xff3e80
    static void destroyChoices(int* p);     // 0xff3e90

    void* mObject[5] = {};                  // +0x08: nn::g3d::ShadingModelObj
    void* mObjectMemory = nullptr;          // +0x30
    ShaderArchive* mArchive = nullptr;      // +0x38
    Ints mOptions{nullptr, nullptr};        // +0x40: number of each option in the shader, or -1
    Ints mChoices{nullptr, nullptr};        // +0x50
    const char* const* mOptionNames = nullptr;  // +0x60
    int mOptionCount = 0;                   // +0x68
    bool mInitialized = false;              // +0x6c
};

class DynamicOptionModel : public ShadingModel {    // vtable 0x1c457c0, size 0x90
public:
    DynamicOptionModel() {}
    virtual ~DynamicOptionModel();
    void initialize(ShaderArchive* archive);
    void* mUnknown70 = nullptr;
    int mUnknown78 = -1;
    std::unique_ptr<DynamicOptionBlock, void (*)(DynamicOptionBlock*)> mBlock{nullptr, nullptr};    // +0x80
};

class ShapeAnimModel : public DynamicOptionModel {  // vtable 0x1c46f88
public:
    ShapeAnimModel() {}
    virtual ~ShapeAnimModel();
    void initialize(ShaderArchive* archive);
};

class WaterModel : public ShadingModel {    // vtable 0x1c47d00, size 0x90
public:
    WaterModel() {}
    virtual ~WaterModel();
    void initialize(ShaderArchive* archive);
    void* mUnknown70 = nullptr;
    int mUnknown78 = -1;
    std::unique_ptr<WaterDynamicOptionBlock, void (*)(WaterDynamicOptionBlock*)> mBlock{nullptr, nullptr};  // +0x80
};

class LightCullingModel : public ShadingModel {     // vtable 0x1c459a0, size 0x80
public:
    LightCullingModel() {}
    virtual ~LightCullingModel();
    void initialize(ShaderArchive* archive);
    bool update(int frame);
    std::unique_ptr<LightCullingDynamicOptionBlock, void (*)(LightCullingDynamicOptionBlock*)> mBlock{nullptr, nullptr};    // +0x70
};

class ShaderSelector {      // vtable 0x1c34c30, size 0x50
public:
    ShaderSelector() {}
    ROOT_TYPE(ShaderSelector)
    virtual ~ShaderSelector();              // 0xfde0c0
    virtual void initialize(ShadingModel* model, ShaderShape* shape);   // 0xfde360
    void* mUnknown08[9] = {};
};

class PerObjectSelector : public ShaderSelector {   // vtable 0x1c45700, size 0x60
public:
    PerObjectSelector() {}
    virtual ~PerObjectSelector();
    void initialize(ShadingModel* model, ShaderShape* shape);
    virtual void update(int frame);
    std::unique_ptr<PerObjectBlock, void (*)(PerObjectBlock*)> mBlock{nullptr, nullptr};    // +0x50
};
class ShapeAnimSelector : public ShaderSelector {   // vtable 0x1c47028
public:
    virtual ~ShapeAnimSelector();
};
class WaterSelector : public ShaderSelector {       // vtable 0x1c47e18
public:
    virtual ~WaterSelector();
};

// Selectors for full screen effects: the options have fixed values.
class StaticSelector : public ShaderSelector {
public:
    void initialize(ShadingModel* model, ShaderShape* shape);       // 0x1061dc0
    virtual const char* const (*getOptions(int* count) const)[2] = 0;
};
#define STATIC_SELECTOR(Class) \
    class Class : public StaticSelector { \
    public: \
        const char* const (*getOptions(int* count) const)[2]; \
    };

class ShaderFactory {
public:
    virtual ShaderSelector* createSelector(ShadingModel* model, ShaderShape* shape) = 0;
    virtual void destroySelector(ShaderSelector* selector) = 0;
    virtual ShadingModel* createModel(ShaderArchive* archive) = 0;
    virtual void destroyModel(ShadingModel* model) = 0;
    virtual ~ShaderFactory() {}
};
#define SHADER_FACTORY(Class, Selector, Model) \
    class Class : public ShaderFactory { \
    public: \
        ShaderSelector* createSelector(ShadingModel* model, ShaderShape* shape) { \
            Selector* selector = createInHeap<Selector>(); \
            selector->Selector::initialize(model, shape); \
            return selector; \
        } \
        void destroySelector(ShaderSelector* selector) { destroyInHeap(selector); } \
        ShadingModel* createModel(ShaderArchive* archive) { \
            Model* model = createInHeap<Model>(); \
            model->Model::initialize(archive); \
            return model; \
        } \
        void destroyModel(ShadingModel* model) { destroyInHeap(model); } \
        virtual ~Class(); \
    };

SHADER_FACTORY(PerObjectFactory, PerObjectSelector, DynamicOptionModel)   // vtable 0x1c45510
SHADER_FACTORY(PlainFactory, ShaderSelector, ShadingModel)   // vtable 0x1c45550
SHADER_FACTORY(ShapeAnimFactory, ShapeAnimSelector, ShapeAnimModel)   // vtable 0x1c45590
SHADER_FACTORY(LightCullingFactory, ShaderSelector, LightCullingModel)   // vtable 0x1c455d0
SHADER_FACTORY(WaterFactory, WaterSelector, WaterModel)   // vtable 0x1c45610
SHADER_FACTORY(ModelFactory, ShaderSelector, DynamicOptionModel)   // vtable 0x1c45650

}  // namespace engine

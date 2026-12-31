#pragma once
#include <stdint.h>
#include "nn/Vector3f.h"
#include "util/TypeInfo.h"

// Only what the game code uses of the passes that make up a frame. The parent project has the whole classes in its
// own engine/RenderPass.h and engine/PostProcess.h; class names and ids are taken from there.
namespace engine {

class RenderPass {
public:
    TYPE_INFO_ROOT(RenderPass);
    virtual ~RenderPass();
    RenderPass* find(uint8_t id) const;  // 0x0ffc760, the pass with this id in the tree below

    void setEnabled(bool enabled) { mEnabled = enabled; }

    uint8_t mId;        // 0x08
    bool mEnabled;      // 0x09
    char _0a[0x66];
};

// Runs the effects below.
class PostProcessPass : public RenderPass {
public:
    TYPE_INFO(PostProcessPass, RenderPass);
    enum { ID = 7 };
};

class PostProcessPass21 : public RenderPass { public: enum { ID = 0x21 }; };  // has the place of bloom, name not known
class PostProcessBloom : public RenderPass { public: enum { ID = 0x22 }; };
class PostProcessSsao : public RenderPass { public: enum { ID = 0x23 }; };
class PostProcessFade : public RenderPass { public: enum { ID = 0x27 }; };

class PostProcessDepthOfField : public RenderPass {
public:
    enum { ID = 0x25 };
    char _070[0x510];
    float _580[8];     // 0x580
    char _5a0[0x18];
    float _5b8;
    char _5bc[0x3c];
    float _5f8;
    char _5fc[0x34];
    nn::util::Vector3f _630;  // 0x630, only x and y are used here
    float _640[4];     // 0x640
    char _650[0x40];
    float _690[2];     // 0x690
    char _698[8];
    float _6a0[4];     // 0x6a0
    char _6b0[0x2a0];
    int _950;          // 0x950
};

class PostProcessColorFilter : public RenderPass {
public:
    enum { ID = 0x26 };
    char _070[0x330];
    float _3a0;
    float _3a4;
    float _3a8;
    char _3ac[0x24];
    float _3d0;
    char _3d4[4];
    float _3d8;
    char _3dc[0xe4];
    float _4c0;
    char _4c4[0x14];
    float _4d8;
    char _4dc[0x2c];
    float mExposure;  // 0x508
};

// What draws the frame: only the look-up of its passes is known.
class Renderer {
public:
    virtual void _0(); virtual void _1(); virtual void _2(); virtual void _3(); virtual void _4(); virtual void _5(); virtual void _6();
    virtual void _7(); virtual void _8(); virtual void _9(); virtual void _10(); virtual void _11(); virtual void _12(); virtual void _13();
    virtual RenderPass* pass(uint8_t id);  // vtable +0x70
};

}  // namespace engine

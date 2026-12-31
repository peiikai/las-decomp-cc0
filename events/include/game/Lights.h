#pragma once
#include <array>
#include <cstdint>

// The lights of the level that stand at a place. All names are guesses.
struct PointLight {
    void setPart(float part) { mIntensity = part * mFullIntensity; }

    char _00[8];
    float mIntensity;      // 0x08
    char _0c[0x84];
    int mId;               // 0x90, its own number, or -1 if there is none here
    char _94[4];
    float mFullIntensity;  // 0x98
};
static_assert(sizeof(PointLight) == 0x9c, "size");

struct PointLights {
    enum { cNone = -1 };

    // Goes over the lights that are there.
    struct Iterator {
        explicit Iterator(PointLights* lights);  // 0x07db8e0
        PointLight& operator*() const { return *mLight; }
        bool isAtEnd() const { return mLight == mLights->mLights.end(); }
        void next() {
            for (;;) {
                if (mLight == &mLights->mLights[31]) break;
                if (mLight[1].mId != cNone) {
                    ++mLight;
                    ++mIndex;
                    return;
                }
                ++mLight;
                if (mIndex >= mLights->mCount) break;
            }
            mLight = mLights->mLights.end();
        }

        PointLights* mLights;  // 0x00
        PointLight* mLight;    // 0x08
        int mIndex;            // 0x10
    };

    PointLight* find(int id) {
        PointLight& light = mLights.at(id);
        return light.mId == id ? &light : nullptr;
    }

    std::array<PointLight, 32> mLights;  // 0x0000
    int mCount;                          // 0x1380
};

class LightManager {
public:
    char _00[0x10];
    struct LightScene {
        char _00[0x10];
        PointLights mLights;  // 0x10
    }* mScene;  // 0x10
};

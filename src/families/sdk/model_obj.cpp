// build: lto ../../engine/ResDic.cpp
// flags: -g
// Looking up a bone by its name; inlined into the functions of member_find.cpp when linking. In a file of its own: the key of the search
// is a local object, which would keep the last call of those functions from becoming a jump.
#include "sdk/model_obj.h"

namespace engine {
__attribute__((always_inline)) int ModelObj::findBone(const char* name) const {
    const nn::util::ResDic* names = mSkeleton->mRes->mBones->mNames;
    if (__builtin_expect(names != nullptr, 1)) return names->find(name);
    return -1;
}
}

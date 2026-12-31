// build: lto
// Clears or sets a bit in the settings of every material of a model. Names are guesses.
#include <memory>
#define KEEP __attribute__((used))

namespace per {
struct MaterialState { unsigned mFlags; unsigned _4, _8, _c; };
#define V(n) virtual void v##n();
struct Settings {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22)
    virtual MaterialState getState() const;                          // 0xb8
};
struct Material {
    virtual void _0();
    char _8[0x10];
    Settings* mSettings;                                             // 0x18
    MaterialState getState() const noexcept { return mSettings->getState(); }
};
struct Model {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18)
    virtual void setState(unsigned material, const MaterialState& s);   // 0x98
    V(20) V(21) V(22)
    virtual unsigned getMaterialCount() const;                       // 0xb8
    virtual const std::shared_ptr<Material>& getMaterial(unsigned i) const;                // 0xc0
};
struct Shown {
    Model* mModel;                                                   // 0x0
    template <unsigned BITS> KEEP void clearBits() {
        if (!mModel) return;
        for (unsigned i = 0; i < mModel->getMaterialCount(); i++) {
            MaterialState s = mModel->getMaterial(i)->getState();
            s.mFlags &= ~BITS;
            mModel->setState(i, s);
        }
    }
    template <unsigned BITS> KEEP void setBits() {
        if (!mModel) return;
        for (unsigned i = 0; i < mModel->getMaterialCount(); i++) {
            MaterialState s = mModel->getMaterial(i)->getState();
            s.mFlags |= BITS;
            mModel->setState(i, s);
        }
    }
    KEEP void clearLayers(const unsigned& layers);
};
template void Shown::clearBits<0x200>();
template void Shown::clearBits<0x800>();
template void Shown::clearBits<0x80000000>();
template void Shown::setBits<0x80>();
template void Shown::setBits<0x200>();
template void Shown::setBits<0x2000>();
template void Shown::setBits<0x800>();
template void Shown::setBits<0x800000>();
void Shown::clearLayers(const unsigned& layers) {                    // 0x1791d0
    if (!mModel) return;
    for (unsigned i = 0; i < mModel->getMaterialCount(); i++) {
        MaterialState s = mModel->getMaterial(i)->getState();
        s.mFlags &= ~(layers << 5);
        mModel->setState(i, s);
    }
}
// The same with the layers by value (0xeff20).
struct ShownToo : Shown { KEEP void clearLayersOf(unsigned layers); };
void ShownToo::clearLayersOf(unsigned layers) {
    if (!mModel) return;
    for (unsigned i = 0; i < mModel->getMaterialCount(); i++) {
        MaterialState s = mModel->getMaterial(i)->getState();
        s.mFlags &= ~(layers << 5);
        mModel->setState(i, s);
    }
}
}
// family 0x0446c60 _ZN3per5Shown9clearBitsILj512EEEvv
// family 0x05cc240 _ZN3per5Shown9clearBitsILj2048EEEvv
// family 0x0622560 _ZN3per5Shown9clearBitsILj2147483648EEEvv
// family 0x01791d0 _ZN3per5Shown11clearLayersERKj
// family 0x00eff20 _ZN3per8ShownToo13clearLayersOfEj
// family 0x01cc210 _ZN3per5Shown7setBitsILj128EEEvv
// family 0x0442270 _ZN3per5Shown7setBitsILj512EEEvv
// family 0x04ab120 _ZN3per5Shown7setBitsILj8192EEEvv
// family 0x05cbee0 _ZN3per5Shown7setBitsILj2048EEEvv
// family 0x0769c50 _ZN3per5Shown7setBitsILj8388608EEEvv

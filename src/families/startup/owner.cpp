// Destructor of a pointer that owns its object, where the object's own destructor is a call.
namespace per {
struct Owned { ~Owned(); char _[8]; };
struct Owner {
    ~Owner();
    Owned* mObject;
};
Owner::~Owner() {
    Owned* p = mObject;
    mObject = nullptr;
    if (p) delete p;
}
}
// family 0x00bd3f0 _ZN3per5OwnerD2Ev

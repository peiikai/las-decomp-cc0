// build: lto ../lib/types.cpp
#include <vector>
#include <unordered_map>
#define V(n) virtual void v##n();
namespace birth {
struct Shapes55 { V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) virtual void show(int index, bool isOn); };
struct Group55 { std::vector<short> mShapes; bool mIsOn; };         // guess: shapes that are shown and hidden together
struct Groups55 {
    Group55* find(int number);
    void* _0; Shapes55* mShapes; void* _10; std::unordered_map<int, Group55> mGroups;
};
Group55* Groups55::find(int number) {
    auto found = mGroups.find(number);
    return found == mGroups.end() ? nullptr : &found->second;
}
}

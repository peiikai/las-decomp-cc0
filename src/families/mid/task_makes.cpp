// Objects made with std::make_shared from a function and a few references. Two classes (vtables of the count blocks 0x1bc3fb0 and 0x1bbc110);
// the game has one constructor for each set of argument types. Names are guesses.
// build: lto
#include <functional>
#include <memory>
namespace per {
struct Argument;
using Work = std::function<void(Argument*)>;                             // the argument types are guesses
using LongWork = std::function<bool(Argument*)>;
struct TaskRoot : std::enable_shared_from_this<TaskRoot> { virtual ~TaskRoot(); };
// N only tells the constructors apart.
template <int N, class... A> struct Task : TaskRoot {                      // 0xa0 bytes
    Task(Work work, A&... more);
    ~Task() override;
    char _18[0x88];
};
template <int N, class... A> struct LongTask : TaskRoot {                  // 0xc0 bytes
    LongTask(LongWork work, A&... more);
    ~LongTask() override;
    char _18[0xa8];
};
struct Follower : TaskRoot {                                               // 0xa0 bytes
    Follower(std::shared_ptr<TaskRoot> followed);
    ~Follower() override;
    char _18[0x88];
};
int countParts(TaskRoot* at);
// Stands for 0x0898450, written only as far as its caller sees it: it reads the pointer it gets and keeps it nowhere.
__attribute__((noinline)) Follower::Follower(std::shared_ptr<TaskRoot> followed) { *(int*)_18 = countParts(followed.get()); }
}
#define A1 per::Argument
#define MAKE(Name_, Class_, Params_, Args_) \
    __attribute__((used)) void make##Name_ Params_ { p = std::make_shared<Class_>Args_; p = std::make_shared<Class_>Args_; }
#define P0 (std::shared_ptr<per::TaskRoot>& p, const per::Work& f)
#define P1 (std::shared_ptr<per::TaskRoot>& p, const per::Work& f, A1& a)
#define P2 (std::shared_ptr<per::TaskRoot>& p, const per::Work& f, A1& a, A1& b)
#define P3 (std::shared_ptr<per::TaskRoot>& p, const per::Work& f, A1& a, A1& b, A1& c)
#define P6 (std::shared_ptr<per::TaskRoot>& p, const per::Work& f, A1& a, A1& b, A1& c, A1& d, A1& e, A1& g)
#define L0 (std::shared_ptr<per::TaskRoot>& p, const per::LongWork& f)
#define L1 (std::shared_ptr<per::TaskRoot>& p, const per::LongWork& f, A1& a)
#define L6 (std::shared_ptr<per::TaskRoot>& p, const per::LongWork& f, A1& a, A1& b, A1& c, A1& d, A1& e, A1& g)
namespace per {
using Task0 = Task<0, Argument, Argument, Argument>;
using Task1 = Task<1, Argument>;
using Task2 = Task<2, Argument>;
using Task3 = Task<3, Argument, Argument, Argument>;
using Task4 = Task<4, Argument, Argument>;
using Long0 = LongTask<0>;
using Long1 = LongTask<1, Argument>;
using Long2 = LongTask<2>;
using Long3 = LongTask<3>;
using Long4 = LongTask<4, Argument>;
using Long5 = LongTask<5, Argument, Argument, Argument, Argument, Argument, Argument>;
using Long6 = LongTask<6, Argument>;
}

// family 0x0861bb0 _ZNSt3__110shared_ptrIN3per4TaskILi0EJNS1_8ArgumentES3_S3_EEEE11make_sharedIJRKNS_8functionIFvPS3_EEERS3_SD_SD_EEES5_DpOT_
MAKE(Task0, per::Task0, P3, (f, a, b, c))
// family 0x08679f0 _ZNSt3__110shared_ptrIN3per4TaskILi1EJNS1_8ArgumentEEEEE11make_sharedIJRKNS_8functionIFvPS3_EEERS3_EEES5_DpOT_
MAKE(Task1, per::Task1, P1, (f, a))
// family 0x09bf520 _ZNSt3__110shared_ptrIN3per4TaskILi2EJNS1_8ArgumentEEEEE11make_sharedIJRKNS_8functionIFvPS3_EEERS3_EEES5_DpOT_
MAKE(Task2, per::Task2, P1, (f, a))
// family 0x0e569f0 _ZNSt3__110shared_ptrIN3per4TaskILi3EJNS1_8ArgumentES3_S3_EEEE11make_sharedIJRKNS_8functionIFvPS3_EEERS3_SD_SD_EEES5_DpOT_
MAKE(Task3, per::Task3, P3, (f, a, b, c))
// family 0x0e58a60 _ZNSt3__110shared_ptrIN3per4TaskILi4EJNS1_8ArgumentES3_EEEE11make_sharedIJRKNS_8functionIFvPS3_EEERS3_SD_EEES5_DpOT_
MAKE(Task4, per::Task4, P2, (f, a, b))
// family 0x098f740 _ZNSt3__110shared_ptrIN3per8LongTaskILi0EJEEEE11make_sharedIJRKNS_8functionIFbPNS1_8ArgumentEEEEEEES4_DpOT_
MAKE(Long0, per::Long0, L0, (f))
// family 0x0a53f80 _ZNSt3__110shared_ptrIN3per8LongTaskILi1EJNS1_8ArgumentEEEEE11make_sharedIJRKNS_8functionIFbPS3_EEERS3_EEES5_DpOT_
MAKE(Long1, per::Long1, L1, (f, a))
// family 0x0a96e50 _ZNSt3__110shared_ptrIN3per8LongTaskILi2EJEEEE11make_sharedIJRKNS_8functionIFbPNS1_8ArgumentEEEEEEES4_DpOT_
MAKE(Long2, per::Long2, L0, (f))
// family 0x0b3d230 _ZNSt3__110shared_ptrIN3per8LongTaskILi3EJEEEE11make_sharedIJRKNS_8functionIFbPNS1_8ArgumentEEEEEEES4_DpOT_
MAKE(Long3, per::Long3, L0, (f))
// family 0x0ca6830 _ZNSt3__110shared_ptrIN3per8LongTaskILi4EJNS1_8ArgumentEEEEE11make_sharedIJRKNS_8functionIFbPS3_EEERS3_EEES5_DpOT_
MAKE(Long4, per::Long4, L1, (f, a))
// family 0x0d71c30 _ZNSt3__110shared_ptrIN3per8LongTaskILi5EJNS1_8ArgumentES3_S3_S3_S3_S3_EEEE11make_sharedIJRKNS_8functionIFbPS3_EEERS3_SD_SD_SD_SD_SD_EEES5_DpOT_
MAKE(Long5, per::Long5, L6, (f, a, b, c, d, e, g))
// family 0x0d74fa0 _ZNSt3__110shared_ptrIN3per8LongTaskILi6EJNS1_8ArgumentEEEEE11make_sharedIJRKNS_8functionIFbPS3_EEERS3_EEES5_DpOT_
MAKE(Long6, per::Long6, L1, (f, a))
// family 0x0897c60 _ZNSt3__110shared_ptrIN3per8FollowerEE11make_sharedIJRKNS0_INS1_8TaskRootEEEEEES3_DpOT_
MAKE(Follower, per::Follower, (std::shared_ptr<per::TaskRoot>& p, const std::shared_ptr<per::TaskRoot>& f), (f))

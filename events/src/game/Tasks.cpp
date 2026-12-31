// Work that goes on for several frames, and what comes after it.
#include "game/Tasks.h"

namespace event {

// 0x07e6040 _ZN5event8StepTask5startERKNSt3__110shared_ptrINS_10ActionTaskEEE
// 0x07e6750 _ZN5event8StepTask4nextEv
// 0x07e77d0 _ZN5event8StepTaskD2Ev
// 0x07e7690 _ZN5event8StepTaskD1Ev
// 0x07e76d0 _ZN5event8StepTask5endedEv
// 0x07e76e0 _ZN5event8StepTask6isDoneEv
// 0x07e7700 _ZN5event8StepTask4skipEv
// 0x07e7750 _ZN5event8StepTask9isSkippedEv
// 0x07e7760 _ZTv0_n24_N5event8StepTaskD1Ev
// 0x07e7770 _ZTv0_n24_N5event8StepTaskD0Ev
// 0x07e77a0 _ZTv0_n32_N5event8StepTask4skipEv
// 0x07e77b0 _ZTv0_n40_N5event8StepTask9isSkippedEv
// 0x07e76a0 _ZN5event8StepTaskD0Ev
// 0x07e78f0 _ZNSt3__120__shared_ptr_emplaceIN5event8StepTaskENS_9allocatorIS2_EEED2Ev
// 0x07e7920 _ZNSt3__120__shared_ptr_emplaceIN5event8StepTaskENS_9allocatorIS2_EEED0Ev
// 0x07e7960 _ZNSt3__120__shared_ptr_emplaceIN5event8StepTaskENS_9allocatorIS2_EEE16__on_zero_sharedEv
// 0x07e5f00 _ZNSt3__112__deque_baseINS_8functionIFNS_10shared_ptrIN5event10ActionTaskEEEvEEENS_9allocatorIS7_EEE5clearEv

// 0x07e57a0 _ZN5event7waitForERKNSt3__110shared_ptrI8WaitableEERKNS0_8functionIFvvEEE
std::shared_ptr<ActionTask> waitFor(const std::shared_ptr<Waitable>& work, const std::function<void()>& onSkip) {
    auto task = std::make_shared<WaitTask>(work, onSkip);
    return task;
}

// 0x07e85c0 _ZNSt3__110shared_ptrIN5event8WaitTaskEE11make_sharedIJRKNS0_I8WaitableEERKNS_8functionIFvvEEEEEES3_DpOT_
// 0x07e86b0 _ZN5event8WaitTaskC1ERKNSt3__110shared_ptrI8WaitableEERKNS1_8functionIFvvEEE
// 0x07e87e0 _ZN5event8WaitTask5endedEv
// 0x07e8810 _ZN5event8WaitTask4skipEv
// 0x07e88a0 _ZN5event8WaitTask9isSkippedEv
// 0x07e88b0 _ZTv0_n24_N5event8WaitTaskD1Ev
// 0x07e88c0 _ZTv0_n24_N5event8WaitTaskD0Ev
// 0x07e88f0 _ZTv0_n32_N5event8WaitTask4skipEv
// 0x07e8900 _ZTv0_n40_N5event8WaitTask9isSkippedEv
// 0x07e87a0 _ZN5event8WaitTaskD1Ev
// 0x07e87b0 _ZN5event8WaitTaskD0Ev
// 0x07e8800 _ZN5event8WaitTask6isDoneEv
// 0x07e89c0 _ZNSt3__120__shared_ptr_emplaceIN5event8WaitTaskENS_9allocatorIS2_EEED2Ev
// 0x07e89f0 _ZNSt3__120__shared_ptr_emplaceIN5event8WaitTaskENS_9allocatorIS2_EEED0Ev
// 0x07e8a30 _ZNSt3__120__shared_ptr_emplaceIN5event8WaitTaskENS_9allocatorIS2_EEE16__on_zero_sharedEv
// 0x07e8650 _ZNSt3__110shared_ptrIN5event8WaitTaskEED2Ev
// 0x07e8920 _ZN5event8WaitTaskD2Ev

// 0x00f7760 _ZN5event7waitForERKNSt3__110shared_ptrINS_10UpdateTaskEEERKNS0_8functionIFvvEEE
std::shared_ptr<WaitUpdateTask> waitFor(const std::shared_ptr<UpdateTask>& work, const std::function<void()>& onSkip) {
    auto task = std::make_shared<WaitUpdateTask>(work, onSkip);
    return task;
}

// 0x00f7c00 _ZNSt3__110shared_ptrIN5event14WaitUpdateTaskEE11make_sharedIJRKNS0_INS1_10UpdateTaskEEERKNS_8functionIFvvEEEEEES3_DpOT_
// 0x00f7cf0 _ZN5event14WaitUpdateTaskC1ERKNSt3__110shared_ptrINS_10UpdateTaskEEERKNS1_8functionIFvvEEE
// 0x00f7e20 _ZN5event14WaitUpdateTask5endedEv
// 0x00f7e50 _ZN5event14WaitUpdateTask6isDoneEv
// 0x00f7e70 _ZN5event14WaitUpdateTask6updateEv
// 0x00f7e80 _ZN5event14WaitUpdateTask4skipEv
// 0x00f7f10 _ZN5event14WaitUpdateTask9isSkippedEv
// 0x00f7f90 _ZN5event14WaitUpdateTaskD2Ev

}  // namespace event

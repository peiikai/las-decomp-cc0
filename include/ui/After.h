// Going on when something is over, for callbacks of any kind: `Tag` makes a type of its own out of each group of functions, because the
// groups ran differently often. The code is the same as in ui/Later.h and actor/Ui.h. Names are guesses. Include "actor/std.h" first.
#pragma once
#ifndef NOESCAPE
#define NOESCAPE __attribute__((noescape))
#define MAKER __attribute__((noinline)) inline
#endif
template <class Tag> struct After {
    typedef std::function<void(Tag)> Next;
    struct Endings { virtual ~Endings(); virtual void v2(); virtual void v3(); virtual int add(const Next& f); };
    struct EndSignal { void* _0; Endings* mListeners; };
    struct Ending { virtual ~Ending(); virtual EndSignal& ended(); virtual bool isOver(); };
    struct Queue {                                                  // one for each thread
        Queue();                                                    // 0x0fd3490
        ~Queue();                                                   // 0x0fd3600
        static Queue& instance() {
            static thread_local Queue queue;
            return queue;
        }
        MAKER void add(const Next& f) { addJob(f); }                // 0x003cc80, body not written here
        void addJob(const Next& f);
        char _0[0x100];
    };
    static void end(std::shared_ptr<Ending> w, Next f) {
        if (w) {
            if (!w->ended().mListeners->add(f)) Queue::instance().add(f);
        } else {
            Queue::instance().add(f);
        }
    }
    static void endOf(const std::shared_ptr<Ending>& w, Next f) {   // the caller keeps the pointer
        if (w) {
            if (!w->ended().mListeners->add(f)) Queue::instance().add(f);
        } else {
            Queue::instance().add(f);
        }
    }
};

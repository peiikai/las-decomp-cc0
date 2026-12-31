#pragma once
// The game calls the thread functions of the C++ library (std::__1::__libcpp_...) that the operating system exports.
#define _LIBCPP_HAS_THREAD_LIBRARY_EXTERNAL
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#include <time.h>
#include <sched.h>
typedef struct {    // 0x20 bytes, laid out like the operating system's own (see the constructor 0xfe2970)
    struct {
        unsigned char state, recursive, unknown2;
        int level, count;
        void* owner;
        int section[2];
    } mutex;
} pthread_mutex_t;
typedef struct { unsigned char state, rest[7]; } pthread_cond_t;    // 8 bytes (std::condition_variable is that large in the game)
 typedef int pthread_once_t; typedef unsigned pthread_t; typedef unsigned pthread_key_t; typedef struct { int a; } pthread_mutexattr_t;
#define PTHREAD_MUTEX_INITIALIZER {{1, 0, 0, 0, 0, 0, {0, 0}}}
#define PTHREAD_COND_INITIALIZER {1}
#define PTHREAD_ONCE_INIT 0
#define PTHREAD_MUTEX_RECURSIVE 1
int pthread_mutexattr_init(pthread_mutexattr_t*); int pthread_mutexattr_settype(pthread_mutexattr_t*, int); int pthread_mutexattr_destroy(pthread_mutexattr_t*); int pthread_mutex_init(pthread_mutex_t*, const pthread_mutexattr_t*); int pthread_mutex_lock(pthread_mutex_t*); int pthread_mutex_trylock(pthread_mutex_t*); int pthread_mutex_unlock(pthread_mutex_t*); int pthread_mutex_destroy(pthread_mutex_t*);
int pthread_cond_signal(pthread_cond_t*); int pthread_cond_broadcast(pthread_cond_t*); int pthread_cond_wait(pthread_cond_t*, pthread_mutex_t*); int pthread_cond_timedwait(pthread_cond_t*, pthread_mutex_t*, const struct timespec*); int pthread_cond_destroy(pthread_cond_t*); int pthread_once(pthread_once_t*, void (*)(void)); pthread_t pthread_self(void); int pthread_equal(pthread_t, pthread_t); int pthread_create(pthread_t*, const void*, void* (*)(void*), void*); int pthread_join(pthread_t, void**); int pthread_detach(pthread_t); int pthread_key_create(pthread_key_t*, void (*)(void*)); void* pthread_getspecific(pthread_key_t); int pthread_setspecific(pthread_key_t, const void*); int nanosleep(const struct timespec*, struct timespec*);
#ifdef __cplusplus
}
#endif

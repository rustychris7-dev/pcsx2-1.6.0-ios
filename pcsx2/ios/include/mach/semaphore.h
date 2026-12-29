#pragma once
#include <mach/mach.h>
typedef mach_port_t semaphore_t;
static inline kern_return_t semaphore_create(task_t, semaphore_t*, int, int){ return 0; }
static inline kern_return_t semaphore_destroy(task_t, semaphore_t){ return 0; }
static inline kern_return_t semaphore_signal(semaphore_t){ return 0; }
static inline kern_return_t semaphore_wait(semaphore_t){ return 0; }
static inline kern_return_t semaphore_timedwait(semaphore_t, struct { unsigned int tv_sec; int tv_nsec; }){ return 0; }

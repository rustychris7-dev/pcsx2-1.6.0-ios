/*  PCSX2 iOS stub: libaio.h */
#pragma once
#include <stdint.h>
#include <sys/types.h>
typedef unsigned long io_context_t;
struct iocb { void* data; unsigned key; short aio_lio_opcode; short aio_reqprio; int aio_fildes; void* buf; size_t nbytes; long long offset; };
struct io_event { uint64_t data; uint64_t obj; int64_t res; int64_t res2; };
static inline int io_setup(int, io_context_t*) { return -1; }
static inline int io_destroy(io_context_t) { return -1; }
static inline int io_submit(io_context_t, long, struct iocb**) { return -1; }
static inline int io_getevents(io_context_t, long, long, struct io_event*, struct timespec*) { return -1; }

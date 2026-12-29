/*  PCSX2 iOS stub: sys/sysctl.h */
#pragma once
#include <sys/types.h>
#include <stddef.h>
static inline int sysctl(const int*, unsigned int, void*, size_t*, void*, size_t) { return -1; }
static inline int sysctlbyname(const char*, void*, size_t*, void*, size_t) { return -1; }

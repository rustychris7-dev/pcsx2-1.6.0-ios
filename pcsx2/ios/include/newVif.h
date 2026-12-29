/*  PCSX2 iOS shim: newVif.h
 *  Interpreter-only build: VIF dynarec/unpack SSE not used.
 */
#pragma once
#include "Vif.h"
#include "VU.h"

typedef unsigned int (__fastcall *nVifCall)(void*, const void*);
typedef void (__fastcall *nVifrecCall)(uptr dest, uptr src);

static inline void VifUnpackSSE_Init() {}
static inline void VifUnpackSSE_Destroy() {}
static inline void dVifReset(int) {}
static inline void dVifClose(int) {}
static inline void dVifRelease(int) {}
static inline void dVifReserve(int) {}

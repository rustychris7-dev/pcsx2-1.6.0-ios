/*  PCSX2 iOS shim: newVif.h
 *  Interpreter-only build: VIF dynarec/unpack SSE not used.
 */
#pragma once
#include "Vif.h"
#include "VU.h"

typedef unsigned int (__fastcall *nVifCall)(void*, const void*);
typedef void (__fastcall *nVifrecCall)(uptr dest, uptr src);

struct nVifStruct {
    alignas(16) u8 buffer[256*16];
    u32 bSize = 0;
    u32 idx = 0;
    void* recReserve = nullptr;
    u8* recWritePtr = nullptr;
    struct { void Reset(){} } vifBlocks;
};

extern __aligned16 nVifStruct nVif[2];
extern __aligned16 nVifCall nVifUpk[(2*2*16)*4];
extern __aligned16 u32 nVifMask[3][4][4];
extern bool newVifDynaRec;

#define _vifT template<int idx>

static inline void VifUnpackSSE_Init() {}
static inline void VifUnpackSSE_Destroy() {}
static inline void dVifReset(int) {}
static inline void dVifClose(int) {}
static inline void dVifRelease(int) {}
static inline void dVifReserve(int) {}
inline void resetNewVif(int idx) { (void)idx; dVifReset(idx); }
inline void closeNewVif(int idx) { (void)idx; dVifClose(idx); }
inline void releaseNewVif(int idx) { (void)idx; dVifRelease(idx); }

template<int idx> static inline void dVifUnpack(const u8*, bool) { (void)idx; }
static inline void nVifUnpack(int, const u8*, uint, bool) {}
static inline void _nVifUnpack(int, const u8*, uint, bool) {}

extern "C" void __fastcall nVifUnpack0_SSE(const void*, const void*);
extern "C" void __fastcall nVifUnpack1_SSE(const void*, const void*);
/*  PCSX2 iOS headless shim: x86emitter/x86_intrin.h
 *  Redirects x86 intrinsics to SIMDE (NEON native on arm64) and removes
 *  x86-only CPUID / xgetbv inline assembly.
 */

#pragma once

#ifndef SIMDE_ENABLE_NATIVE_ALIASES
#define SIMDE_ENABLE_NATIVE_ALIASES 1
#endif

#include <simde/x86/sse4.2.h>

// Suppress the x86-only __attribute__((fastcall)) in Pcsx2Defs.h on arm64.
#ifndef __fastcall
#define __fastcall
#endif

// No cpuid/xgetbv instructions on arm64; provide inert portable equivalents.
inline void cpuid(int CPUInfo[4], int) { CPUInfo[0] = CPUInfo[1] = CPUInfo[2] = CPUInfo[3] = 0; }
inline void cpuidex(int CPUInfo[4], int, int) { cpuid(CPUInfo, 0); }
inline unsigned long long xgetbv(unsigned int) { return 0; }

inline unsigned int _rotr(unsigned int x, int s)
{
    const unsigned int mask = 31u;
    unsigned int r = static_cast<unsigned int>(s) & mask;
    return r ? ((x >> r) | (x << ((32u - r) & mask))) : x;
}
inline unsigned int _rotl(unsigned int x, int s)
{
    const unsigned int mask = 31u;
    unsigned int r = static_cast<unsigned int>(s) & mask;
    return r ? ((x << r) | (x >> ((32u - r) & mask))) : x;
}

#ifndef _MM_MK_INSERTPS_NDX
#define _MM_MK_INSERTPS_NDX(srcField, dstField, zeroMask) (((srcField) << 6) | ((dstField) << 4) | (zeroMask))
#endif

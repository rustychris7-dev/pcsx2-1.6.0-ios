/*  PCSX2 iOS headless shim: immintrin.h -> SIMDE AVX/AVX2/BMI/FMA */
#pragma once
#ifndef SIMDE_ENABLE_NATIVE_ALIASES
#define SIMDE_ENABLE_NATIVE_ALIASES 1
#endif
#include <simde/x86/sse4.2.h>
#include <simde/x86/avx.h>
#include <simde/x86/avx2.h>
#include <simde/x86/bmi.h>
#include <simde/x86/fma.h>

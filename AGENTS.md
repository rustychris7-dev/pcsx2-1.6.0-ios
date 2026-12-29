# PCSX2 1.6.0 -> iOS ARM64 Porting Rules (Target: iPhone XR / A12 / iOS 18.2.1)
- Target Hardware: Apple A12 Bionic (arm64), iOS 18.0+ deployment target, 3 GB RAM ceiling. Keep total emulator RAM + code cache allocations strictly under 1.2 GB (cap EE/VU recompiler code caches to 32MB-64MB).
- SIMD & Intrinsics: Never use raw x86/x64 inline assembly or SSE/AVX headers without #define SIMDE_ENABLE_NATIVE_ALIASES and ../simde headers.
- Strip Desktop Dependencies: Remove all wxWidgets GUI code and dynamic .dll/.so plugin loaders. Statically link GSdx, SPU2-X, and LilyPad into a single pcsx2_core static library.
- CPU Execution: Milestone 1 must compile cleanly in C++ Interpreter mode (EE, IOP, VU0, VU1) with x86 dynarecs disabled. Milestone 2 will backport ARM64 emitters from ../ref-armsx2.
- iOS W^X Memory: Wrap all JIT code-cache writes in #ifdef __APPLE__ blocks using pthread_jit_write_protect_np(0) before writing and pthread_jit_write_protect_np(1) after writing.

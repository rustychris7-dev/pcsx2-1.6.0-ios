/*  PCSX2 iOS headless shim: x86emitter/x86emitter.h
 *  Placeholder namespace; all x86 opcode emitters are excluded on arm64.
 */

#pragma once

#include "Pcsx2Types.h"

namespace x86Emitter
{
struct xIndirect32
{
    u32 value = 0;
};
} // namespace x86Emitter

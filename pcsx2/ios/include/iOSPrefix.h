#pragma once
#include <atomic>
#include <string>
#include <vector>
#include <memory>
#include <cstring>
#include "Pcsx2Types.h"
#include "Utilities/Dependencies.h"
#include "Utilities/General.h"
#include "Utilities/Path.h"
#include <wx/string.h>
#include <wx/filename.h>

#ifndef PCSX2_IOS_FIXED100_DEFINED
#define PCSX2_IOS_FIXED100_DEFINED
struct Fixed100 {
s32 Raw;
Fixed100(s32 raw = 0) : Raw(raw) {}
double ToDouble() const { return Raw / 100.0; }
float ToFloat() const { return Raw / 100.0f; }
s32 GetRaw() const { return Raw; }
bool operator==(const Fixed100& o) const { return Raw == o.Raw; }
bool operator!=(const Fixed100& o) const { return Raw != o.Raw; }
};
#endif

/*  PCSX2 iOS stub: AppConfig.h */
#pragma once
#include "Pcsx2Config.h"
#include <wx/string.h>

namespace AppConfig {
    extern Pcsx2Config::RecompilerOptions& GetRecompilerOptions();
    inline bool IsOkApplyPreset(int) { return true; }
}

struct VsyncMode { enum Enum { Off=0, Standard=1, Adaptive=2 }; };

extern Pcsx2Config g_Conf;

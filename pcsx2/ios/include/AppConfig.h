/*  PCSX2 iOS stub: AppConfig.h */
#pragma once
#include "Pcsx2Config.h"
#include <wx/string.h>

extern Pcsx2Config g_Conf;

enum LimiterModeType : int {
    Limit_Nominal = 0,
    Limit_Turbo,
    Limit_Slomo,
    Limit_Unlimited,
};

namespace AppConfig {
    inline bool IsOkApplyPreset(int) { return true; }
    inline LimiterModeType GetLimiterMode() { return Limit_Nominal; }
    inline void ApplyGsWindowSettings() {}
}
#ifndef PCSX2_IOS_APPCONFIG_GLOBALS_DEFINED
#define PCSX2_IOS_APPCONFIG_GLOBALS_DEFINED
inline LimiterModeType g_LimiterMode = Limit_Nominal;
#endif

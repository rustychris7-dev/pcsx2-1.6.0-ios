/*  PCSX2 iOS stub: AppConfig.h */
#pragma once
#include "Config.h"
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

// Minimal GUI config stubs referenced by core.
struct AppConfigStub {
    struct GSWindowOptions {
        bool CloseOnEsc = false;
        bool IsToggleFullscreenOnDoubleClick() const { return false; }
        bool IsToggleAspectRatioSwitch() const { return false; }
        bool IsFullscreen() const { return false; }
        int AspectRatio = 0;
        int WindowPosX = 0; int WindowPosY = 0;
        int WindowSizeW = 0; int WindowSizeH = 0;
    } GSWindow;
    struct FramerateOptions { bool SkipOnLimit = false; bool SkipOnTurbo = false; } Framerate;
};
inline AppConfigStub g_Conf_App;
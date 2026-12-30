/*  PCSX2 iOS stub: AppConfig.h */
#pragma once
#include "Config.h"
#include <wx/string.h>
#include <wx/filename.h>

enum LimiterModeType : int {
    Limit_Nominal = 0,
    Limit_Turbo,
    Limit_Slomo,
    Limit_Unlimited,
};

struct Pcsx2Config_Ios : public Pcsx2Config {
    struct CurrentGameArgs_t { wxString section; bool empty() const { return section.IsEmpty(); } bool DisableSpeedhacks = false; } CurrentGameArgs;
    struct Folders_t { wxDirName Logs; wxDirName Savestates; wxDirName MemoryCards; wxDirName Cheats; wxDirName CheatsWS; } Folders;
    struct FramerateOptions { bool SkipOnLimit=false; bool SkipOnTurbo=false; double NominalScalar=1.0; double SlomoScalar=0.5; double TurboScalar=2.0; } Framerate;
    struct GSWindowOptions_t { bool CloseOnEsc=false; bool IsFullscreen() const { return false; } bool IsToggleFullscreenOnDoubleClick() const { return false; } bool IsToggleAspectRatioSwitch() const { return false; } int AspectRatio=0; wxString AspectRatioDefault; } GSWindow;
    struct EmuOptions_t { int CdvdVerboseReads=0; bool EnablePatches=false; bool EnableCheats=false; bool EnableWideScreenPatches=false; bool BackupSavestate=true; } EmuOptions;
    struct BaseFilenames_t { wxString Bios; } BaseFilenames;
    struct CurrentIRX_t { wxString empty() const { return wxString(); } } CurrentIRX;
    wxString GzipIsoIndexTemplate;
    wxString CurrentBlockdump;
    wxString CdvdSource;
};

inline Pcsx2Config_Ios g_Conf_instance;
inline Pcsx2Config_Ios* g_Conf = &g_Conf_instance;

namespace AppConfig {
    inline bool IsOkApplyPreset(int) { return true; }
    inline LimiterModeType GetLimiterMode() { return Limit_Nominal; }
    inline void ApplyGsWindowSettings() {}
    inline void SetSkipFrameOnTurbo(bool) {}
    inline void SetSkipFrameOnLimit(bool) {}
    struct Global { struct { const char* DisablePresets = ""; } GS; } inline gs;
    inline const char* GET_GS() { return ""; }
}

#ifndef PCSX2_IOS_APPCONFIG_GLOBALS_DEFINED
#define PCSX2_IOS_APPCONFIG_GLOBALS_DEFINED
inline LimiterModeType g_LimiterMode = Limit_Nominal;
#endif

struct AppConfigStub {
    struct GSWindowOptions { bool CloseOnEsc = false; bool IsToggleFullscreenOnDoubleClick() const { return false; } bool IsToggleAspectRatioSwitch() const { return false; } bool IsFullscreen() const { return false; } int AspectRatio = 0; int WindowPosX = 0; int WindowPosY = 0; int WindowSizeW = 0; int WindowSizeH = 0; } GSWindow;
    struct FramerateOptions { bool SkipOnLimit = false; bool SkipOnTurbo = false; } Framerate;
};
inline AppConfigStub g_Conf_App;
struct Pcsx2Config_Ios;
extern Pcsx2Config_Ios* g_Conf;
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
    struct CurrentGameArgs_t { wxString section; bool empty() const { return section.IsEmpty(); } bool DisableSpeedhacks = false; const char* c_str() const { return section.c_str(); } operator wxString() const { return section; } } CurrentGameArgs;
    struct Folders_t { wxDirName Logs; wxDirName Savestates; wxDirName MemoryCards; wxDirName Cheats; wxDirName CheatsWS; wxDirName Bios; } Folders;
    struct FramerateOptions { bool SkipOnLimit=false; bool SkipOnTurbo=false; double NominalScalar=1.0; double SlomoScalar=0.5; double TurboScalar=2.0; } Framerate;
    struct GSWindowOptions_t { bool CloseOnEsc=false; bool IsFullscreen() const { return false; } bool IsToggleFullscreenOnDoubleClick() const { return false; } bool IsToggleAspectRatioSwitch() const { return false; } int AspectRatio=0; wxString AspectRatioDefault; int FMVAspectRatioSwitch = 0; } GSWindow;
    struct EmuOptions_t {
        int CdvdVerboseReads=0; bool EnablePatches=false; bool EnableCheats=false; bool EnableWideScreenPatches=false; bool BackupSavestate=true;
        operator Pcsx2Config&() const { static Pcsx2Config s_cfg; return s_cfg; }
    } EmuOptions;
    struct BaseFilenames_t { wxString Bios; } BaseFilenames;
    struct CurrentIRX_t { wxString id; wxString empty() const { return id; } size_t Length() const { return id.Length(); } const char* c_str() const { return id.c_str(); } } CurrentIRX;
    wxString GzipIsoIndexTemplate;
    wxString CurrentBlockdump;
    wxString CdvdSource;
    wxString FullpathToBios() const { return BaseFilenames.Bios; }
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
enum { FMV_AspectRatio_Switch_Off = 0 };
#endif

struct Pcsx2Config_Ios;
extern Pcsx2Config_Ios* g_Conf;
struct AppConfigStub {
    struct GSWindowOptions { bool CloseOnEsc = false; bool IsToggleFullscreenOnDoubleClick() const { return false; } bool IsToggleAspectRatioSwitch() const { return false; } bool IsFullscreen() const { return false; } int AspectRatio = 0; int WindowPosX = 0; int WindowPosY = 0; int WindowSizeW = 0; int WindowSizeH = 0; } GSWindow;
    struct FramerateOptions { bool SkipOnLimit = false; bool SkipOnTurbo = false; } Framerate;
};
inline AppConfigStub g_Conf_App;
#ifndef PCSX2_PATHDEFS_STUB
#define PCSX2_PATHDEFS_STUB
namespace PathDefs { inline wxString Base() { return wxString(); } }
 inline wxDirName GetCheats() { return wxDirName(wxString("cheats")); }
#endif

extern "C" void CALLBACK PADsetSlot(u8 port, u8 slot);
extern "C" s32 CALLBACK GSopen2(void* pDsp, u32 flags);
extern "C" void CALLBACK GSsetVsync(int enabled);

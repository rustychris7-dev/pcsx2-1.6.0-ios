/*  PCSX2 iOS headless shim definitions
 *  Provides the small set of globals declared by the wx/x86 replacement headers.
 */

#include "wx/gdicmn.h"
#include "x86emitter/tools.h"

// wxDefaultRect is defined by common/src/Utilities/IniInterface.cpp.
const wxPoint wxDefaultPosition(wxDefaultCoord, wxDefaultCoord);
const wxSize wxDefaultSize(wxDefaultCoord, wxDefaultCoord);

__aligned16 x86capabilities x86caps;
SSE_MXCSR MXCSR_Mask;

const wxChar* pxExpandMsg(const wxChar* englishContent) { return englishContent; }
const wxChar* pxGetTranslation(const wxChar* message) { return message; }
bool pxIsEnglish(int) { return true; }

wxString fromUTF8(const char* src) { return wxString(src); }
wxString fromAscii(const char* src) { return wxString(src); }

const wxChar* EnumToString(SSE_RoundMode id)
{
    switch (id) {
        case SSEround_Nearest: return L"Nearest";
        case SSEround_NegInf:  return L"Negative Infinity";
        case SSEround_PosInf:  return L"Positive Infinity";
        case SSEround_Chop:    return L"Chop";
        default:               return L"Unknown";
    }
}

// --- Minimal GS/PAD/SPU2 plugin entry stubs for static link (syntax-check) ---
#include "PS2Edefs.h"
extern "C" {
s32  CALLBACK GSinit() { return 0; }
void CALLBACK GSshutdown() {}
s32  CALLBACK GSopen2(void*, u32) { return 0; }
void CALLBACK GSclose() {}
void CALLBACK GSsetVsync(int) {}
void CALLBACK GSreset() {}
void CALLBACK GSgifTransfer1(u32*, u32) {}
void CALLBACK GSgifTransfer2(u32*, u32) {}
void CALLBACK GSgifTransfer3(u32*, u32) {}
void CALLBACK GSvsync(int) {}

s32  CALLBACK PADinit(u32) { return 0; }
void CALLBACK PADshutdown() {}
s32  CALLBACK PADopen(void*) { return 0; }
void CALLBACK PADclose() {}
u8   CALLBACK PADstartPoll(int) { return 0; }
u8   CALLBACK PADpoll(u8) { return 0; }

s32  CALLBACK SPU2init() { return 0; }
void CALLBACK SPU2shutdown() {}
s32  CALLBACK SPU2open(void*) { return 0; }
void CALLBACK SPU2close() {}
}

extern "C" void CALLBACK GSsetFrameSkip(int) {}
extern "C" void CALLBACK GSsetExclusive(int) {}

void CALLBACK GSsetSettingsDir(const char*) {}
#include "PS2Edefs.h"
#include "System.h"
#include "Config.h"
#include <cstdint>
#include <cstdio>

extern uint16_t g_ios_pad_mask;
extern uint8_t g_ios_lx, g_ios_ly, g_ios_rx, g_ios_ry;

static SysCpuProviderPack* g_ios_cpu_providers = nullptr;
SysCpuProviderPack& GetCpuProviders() {
if (!g_ios_cpu_providers) g_ios_cpu_providers = new SysCpuProviderPack();
return *g_ios_cpu_providers;
}

namespace Msgbox {
bool Alert(const wxString& text, const wxString& caption, int icon) { printf("[PCSX2 Alert] %s\n", text.c_str()); return true; }
bool OkCancel(const wxString& text, const wxString& caption, int icon) { printf("[PCSX2 OkCancel] %s\n", text.c_str()); return true; }
bool YesNo(const wxString& text, const wxString& caption, int icon) { printf("[PCSX2 YesNo] %s\n", text.c_str()); return true; }
int Assertion(const wxString& text, const wxString& stacktrace) { printf("[PCSX2 Assert] %s\n", text.c_str()); return 0; }
}

static int s_pad_byte = 0;
static uint8_t s_pad_cmd = 0;
extern "C" u8 CALLBACK PADstartPoll(int pad) { s_pad_byte = 0; return 0xff; }
extern "C" u8 CALLBACK PADpoll(u8 value) {
if (s_pad_byte == 0) { s_pad_cmd = value; s_pad_byte++; return 0x73; }
if (s_pad_byte == 1) { s_pad_byte++; return 0x5a; }
uint16_t activeLow = ~g_ios_pad_mask;
int idx = s_pad_byte++ - 2;
if (s_pad_cmd == 0x42) {
if (idx == 0) return (uint8_t)(activeLow & 0xff);
if (idx == 1) return (uint8_t)((activeLow >> 8) & 0xff);
if (idx == 2) return g_ios_rx;
if (idx == 3) return g_ios_ry;
if (idx == 4) return g_ios_lx;
if (idx == 5) return g_ios_ly;
}
return 0xff;
}

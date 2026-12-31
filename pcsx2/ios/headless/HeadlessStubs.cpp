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

extern "C" void CALLBACK PADsetSlot(u8, u8) {}
extern "C" void CALLBACK GSsetSettingsDir(const char*) {}
extern "C" void CALLBACK GSsetBaseMem(void*) {}
extern "C" void CALLBACK GSsetGameCRC(u32, int) {}
extern "C" void CALLBACK GSsetFrameSkip(int) {}
extern "C" void CALLBACK GSsetExclusive(int) {}

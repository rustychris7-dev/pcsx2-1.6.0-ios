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

s32  CALLBACK SPU2init() { return 0; }
void CALLBACK SPU2shutdown() {}
s32  CALLBACK SPU2open(void*) { return 0; }
void CALLBACK SPU2close() {}
}

extern "C" void CALLBACK GSsetFrameSkip(int) {}
extern "C" void CALLBACK GSsetExclusive(int) {}

void CALLBACK GSsetSettingsDir(const char*) {}
#include "PS2Edefs.h"
#include "Config.h"
#include "System.h"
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
bool Alert(const wxString& text, const wxString& caption, int icon) { printf("[Alert] %s\n", text.c_str()); return true; }
bool OkCancel(const wxString& text, const wxString& caption, int icon) { printf("[OkCancel] %s\n", text.c_str()); return true; }
bool YesNo(const wxString& text, const wxString& caption, int icon) { printf("[YesNo] %s\n", text.c_str()); return true; }
int Assertion(const wxString& text, const wxString& stacktrace) { printf("[Assert] %s\n", text.c_str()); return 0; }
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


#include "R5900.h"
#include "R3000A.h"
#include "x86emitter/tools.h"

R5900cpu recCpu = {};
R3000Acpu psxRec = {};

static SysMainMemory* g_ios_vm_mem = nullptr;
SysMainMemory& GetVmMemory() {
if (!g_ios_vm_mem) g_ios_vm_mem = new SysMainMemory();
return *g_ios_vm_mem;
}

SysAllocVM::SysAllocVM() { GetVmMemory().ReserveAll(); }
SysAllocVM::~SysAllocVM() {}


#include "System/SysThreads.h"
#include "DebugTools/Breakpoints.h"
#include "DebugTools/SymbolMap.h"
#include "Pcsx2Defs.h"
#include "Common.h"
typedef void(*Fnptr_Void)();
#include "VUmicro.h"

bool CBreakPoints::breakpointTriggered_ = false;
SymbolMap symbolMap;
void SymbolMap::AddLabel(const char*, u32, int) {}


recMicroVU0::recMicroVU0() {}
recMicroVU1::recMicroVU1() {}

static SysCoreThread* g_ios_core_thread = nullptr;
SysCoreThread& GetCoreThread() {
if (!g_ios_core_thread) g_ios_core_thread = new SysCoreThread();
return *g_ios_core_thread;
}




#include "Plugins.h"
#include "DebugTools/DebugInterface.h"

u32 CBreakPoints::CheckSkipFirst(u32) { return 0; }
BreakPointCond* CBreakPoints::GetBreakPointCondition(u32) { return nullptr; }
auto CBreakPoints::GetMemChecks() -> decltype(CBreakPoints::GetMemChecks()) { return {}; }
u32 __fastcall standardizeBreakpointAddress(u32 addr) { return addr; }
bool DebugInterface::parseExpression(PostfixExpression&, u64&) { return false; }

bool SysCoreThread::HasPendingStateChangeRequest() const { return false; }

extern "C" {
void CALLBACK DEV9async(u32) {}
void CALLBACK SPU2async(u32) {}
void CALLBACK USBasync(u32) {}
}
DEV9handler dev9Handler = nullptr;
USBhandler usbHandler = nullptr;




#include "GS.h"
static SysMtgsThread* g_ios_mtgs = nullptr;
SysMtgsThread& GetMTGS() {
if (!g_ios_mtgs) g_ios_mtgs = new SysMtgsThread();
return *g_ios_mtgs;
}
extern "C" {
u8 CALLBACK DEV9read8(u32) { return 0; }
u16 CALLBACK DEV9read16(u32) { return 0; }
u32 CALLBACK DEV9read32(u32) { return 0; }
void CALLBACK DEV9write8(u32, u8) {}
void CALLBACK DEV9write16(u32, u16) {}
void CALLBACK DEV9write32(u32, u32) {}
u16 CALLBACK SPU2read(u32) { return 0; }
void CALLBACK SPU2write(u32, u16) {}
void CALLBACK SPU2reset() {}
void CALLBACK GSreadFIFO(u64* pMem) { if (pMem) *pMem = 0; }
}

#include "Utilities/Threading.h"

uptr pDsp[2] = {0, 0};
extern "C" int renderswitch = 0;

Exception::PluginOpenError::PluginOpenError(PluginsEnum_t pid) : PluginError(pid) {}

static SysCorePlugins* g_ios_plugins = nullptr;
SysCorePlugins& GetCorePlugins() {
if (!g_ios_plugins) g_ios_plugins = new SysCorePlugins();
return *g_ios_plugins;
}

void Threading::Semaphore::WaitNoCancel() { WaitWithoutYield(); }

extern "C" {
void CALLBACK GSgifTransfer(const u32*, u32) {}
void CALLBACK GSgifSoftReset(u32) {}
void CALLBACK GSinitReadFIFO(u64*) {}
void CALLBACK GSinitReadFIFO2(u64*, int) {}
void CALLBACK GSirqCallback(void (*)()) {}
void CALLBACK GSsetBaseMem(void*) {}
void CALLBACK GSsetGameCRC(int, int) {}
}

#include "R5900OpcodeTables.h"

bool CBreakPoints::IsAddressBreakPoint(u32) { return false; }
std::vector<MemCheck> CBreakPoints::memChecks_;

namespace Exception { wxString PluginError::FormatDiagnosticMessage() const { return L"PluginError"; } wxString PluginError::FormatDisplayMessage() const { return L"PluginError"; } }

namespace R5900 {
namespace Dynarec {
namespace OpcodeImpl {
void recSD() {}
void recSQC2() {}
void recUnknown() {}
}
}
namespace OpcodeDisasm {
void SD(std::string&) {}
void SQC2(std::string&) {}
void Unknown(std::string&) {}
}
}

extern "C" void CALLBACK USBsetRAM(void*) {}





namespace R5900 { namespace Dynarec { namespace OpcodeImpl {
void recBREAK() {}
void recCACHE() {}
void recCOP0_Unknown() {}
void recCOP1_Unknown() {}
void recCOP2() {}
void recMFSA() {}
void recMMI_Unknown() {}
void recMTSA() {}
void recMTSAB() {}
void recMTSAH() {}
void recNULL() {}
void recPREF() {}
void recSYNC() {}
void recSYSCALL() {}
void recTEQ() {}
void recTEQI() {}
void recTGE() {}
void recTGEI() {}
void recTGEIU() {}
void recTGEU() {}
void recTLT() {}
void recTLTI() {}
void recTLTIU() {}
void recTLTU() {}
void recTNE() {}
void recTNEI() {}
}}}


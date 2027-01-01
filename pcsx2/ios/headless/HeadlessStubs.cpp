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

void CALLBACK GSsetSettingsDir(const char*) {}

#include "R5900.h"
#include "R3000A.h"
#include "x86emitter/tools.h"

__aligned16 x86capabilities x86caps;
R5900cpu recCpu = {};
R3000Acpu psxRec = {};

static SysMainMemory* g_ios_vm_mem = nullptr;
SysMainMemory& GetVmMemory() {
if (!g_ios_vm_mem) g_ios_vm_mem = new SysMainMemory();
return *g_ios_vm_mem;
}

SysAllocVM::SysAllocVM() { GetVmMemory().ReserveAll(); }
SysAllocVM::~SysAllocVM() {}

const wxChar* pxExpandMsg(const wxChar* msg) { return msg ? msg : L""; }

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

const wxChar* pxGetTranslation(const wxChar* msg) { return msg ? msg : L""; }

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
const std::vector<MemCheck>& CBreakPoints::GetMemChecks() { static std::vector<MemCheck> empty; return empty; }
auto __fastcall standardizeBreakpointAddress(u32 addr) -> decltype(standardizeBreakpointAddress(addr)) { return {}; }
bool DebugInterface::parseExpression(PostfixExpression&, u64&) { return false; }

bool SysCoreThread::HasPendingStateChangeRequest() const { return false; }

extern "C" {
void CALLBACK DEV9async(u32) {}
void CALLBACK SPU2async(u32) {}
void CALLBACK USBasync(u32) {}
}
DEV9handler dev9Handler = nullptr;
USBhandler usbHandler = nullptr;


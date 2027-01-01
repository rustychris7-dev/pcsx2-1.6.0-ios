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
SysMtgsThread& GetMTGS() { alignas(SysMtgsThread) static char buf[sizeof(SysMtgsThread)] = {}; return *reinterpret_cast<SysMtgsThread*>(buf); }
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


namespace R5900 { namespace OpcodeDisasm {
void ABS_S(std::string&) {}
void ADD(std::string&) {}
void ADD_S(std::string&) {}
void ADDA_S(std::string&) {}
void ADDI(std::string&) {}
void ADDIU(std::string&) {}
void ADDU(std::string&) {}
void AND(std::string&) {}
void ANDI(std::string&) {}
void BC0F(std::string&) {}
void BC0FL(std::string&) {}
void BC0T(std::string&) {}
void BC0TL(std::string&) {}
void BC1F(std::string&) {}
void BC1FL(std::string&) {}
void BC1T(std::string&) {}
void BC1TL(std::string&) {}
void BEQ(std::string&) {}
void BEQL(std::string&) {}
void BGEZ(std::string&) {}
void BGEZAL(std::string&) {}
void BGEZALL(std::string&) {}
void BGEZL(std::string&) {}
void BGTZ(std::string&) {}
void BGTZL(std::string&) {}
void BLEZ(std::string&) {}
void BLEZL(std::string&) {}
void BLTZ(std::string&) {}
void BLTZAL(std::string&) {}
void BLTZALL(std::string&) {}
void BLTZL(std::string&) {}
void BNE(std::string&) {}
void BNEL(std::string&) {}
void BREAK(std::string&) {}
void C_EQ(std::string&) {}
void C_F(std::string&) {}
void C_LE(std::string&) {}
void C_LT(std::string&) {}
void CACHE(std::string&) {}
void CFC1(std::string&) {}
void COP0_Unknown(std::string&) {}
void COP1_Unknown(std::string&) {}
void COP2(std::string&) {}
void CTC1(std::string&) {}
void CVT_S(std::string&) {}
void CVT_W(std::string&) {}
void DADD(std::string&) {}
void DADDI(std::string&) {}
void DADDIU(std::string&) {}
void DADDU(std::string&) {}
void DI(std::string&) {}
void DIV(std::string&) {}
void DIV_S(std::string&) {}
void DIV1(std::string&) {}
void DIVU(std::string&) {}
void DIVU1(std::string&) {}
void DSLL(std::string&) {}
void DSLL32(std::string&) {}
void DSLLV(std::string&) {}
void DSRA(std::string&) {}
void DSRA32(std::string&) {}
void DSRAV(std::string&) {}
void DSRL(std::string&) {}
void DSRL32(std::string&) {}
void DSRLV(std::string&) {}
void DSUB(std::string&) {}
void DSUBU(std::string&) {}
void EI(std::string&) {}
void ERET(std::string&) {}
void J(std::string&) {}
void JAL(std::string&) {}
void JALR(std::string&) {}
void JR(std::string&) {}
void LB(std::string&) {}
void LBU(std::string&) {}
void LD(std::string&) {}
void LDL(std::string&) {}
void LDR(std::string&) {}
void LH(std::string&) {}
void LHU(std::string&) {}
void LQ(std::string&) {}
void LQC2(std::string&) {}
void LUI(std::string&) {}
void LW(std::string&) {}
void LWC1(std::string&) {}
void LWL(std::string&) {}
void LWR(std::string&) {}
void LWU(std::string&) {}
void MADD(std::string&) {}
void MADD_S(std::string&) {}
void MADD1(std::string&) {}
void MADDA_S(std::string&) {}
void MADDU(std::string&) {}
void MADDU1(std::string&) {}
void MAX_S(std::string&) {}
void MFC0(std::string&) {}
void MFC1(std::string&) {}
void MFHI(std::string&) {}
void MFHI1(std::string&) {}
void MFLO(std::string&) {}
void MFLO1(std::string&) {}
void MFSA(std::string&) {}
void MIN_S(std::string&) {}
void MMI_Unknown(std::string&) {}
void MOV_S(std::string&) {}
void MOVN(std::string&) {}
void MOVZ(std::string&) {}
void MSUB_S(std::string&) {}
void MSUBA_S(std::string&) {}
void MTC0(std::string&) {}
void MTC1(std::string&) {}
void MTHI(std::string&) {}
void MTHI1(std::string&) {}
void MTLO(std::string&) {}
void MTLO1(std::string&) {}
void MTSA(std::string&) {}
void MTSAB(std::string&) {}
void MTSAH(std::string&) {}
void MUL_S(std::string&) {}
void MULA_S(std::string&) {}
void MULT(std::string&) {}
void MULT1(std::string&) {}
void MULTU(std::string&) {}
void MULTU1(std::string&) {}
void NEG_S(std::string&) {}
void NOR(std::string&) {}
void OR(std::string&) {}
void ORI(std::string&) {}
void PABSH(std::string&) {}
void PABSW(std::string&) {}
void PADDB(std::string&) {}
void PADDH(std::string&) {}
void PADDSB(std::string&) {}
void PADDSH(std::string&) {}
void PADDSW(std::string&) {}
void PADDUB(std::string&) {}
void PADDUH(std::string&) {}
void PADDUW(std::string&) {}
void PADDW(std::string&) {}
void PADSBH(std::string&) {}
void PAND(std::string&) {}
void PCEQB(std::string&) {}
void PCEQH(std::string&) {}
void PCEQW(std::string&) {}
void PCGTB(std::string&) {}
void PCGTH(std::string&) {}
void PCGTW(std::string&) {}
void PCPYH(std::string&) {}
void PCPYLD(std::string&) {}
void PCPYUD(std::string&) {}
void PDIVBW(std::string&) {}
void PDIVUW(std::string&) {}
void PDIVW(std::string&) {}
void PEXCH(std::string&) {}
void PEXCW(std::string&) {}
void PEXEH(std::string&) {}
void PEXEW(std::string&) {}
void PEXT5(std::string&) {}
void PEXTLB(std::string&) {}
void PEXTLH(std::string&) {}
void PEXTLW(std::string&) {}
void PEXTUB(std::string&) {}
void PEXTUH(std::string&) {}
void PEXTUW(std::string&) {}
void PHMADH(std::string&) {}
void PHMSBH(std::string&) {}
void PINTEH(std::string&) {}
void PINTH(std::string&) {}
void PLZCW(std::string&) {}
void PMADDH(std::string&) {}
void PMADDUW(std::string&) {}
void PMADDW(std::string&) {}
void PMAXH(std::string&) {}
void PMAXW(std::string&) {}
void PMFHI(std::string&) {}
void PMFHL(std::string&) {}
void PMFLO(std::string&) {}
void PMINH(std::string&) {}
void PMINW(std::string&) {}
void PMSUBH(std::string&) {}
void PMSUBW(std::string&) {}
void PMTHI(std::string&) {}
void PMTHL(std::string&) {}
void PMTLO(std::string&) {}
void PMULTH(std::string&) {}
void PMULTUW(std::string&) {}
void PMULTW(std::string&) {}
void PNOR(std::string&) {}
void POR(std::string&) {}
void PPAC5(std::string&) {}
void PPACB(std::string&) {}
void PPACH(std::string&) {}
void PPACW(std::string&) {}
void PREF(std::string&) {}
void PREVH(std::string&) {}
void PROT3W(std::string&) {}
void PSLLH(std::string&) {}
void PSLLVW(std::string&) {}
void PSLLW(std::string&) {}
void PSRAH(std::string&) {}
void PSRAVW(std::string&) {}
void PSRAW(std::string&) {}
void PSRLH(std::string&) {}
void PSRLVW(std::string&) {}
void PSRLW(std::string&) {}
void PSUBB(std::string&) {}
void PSUBH(std::string&) {}
void PSUBSB(std::string&) {}
void PSUBSH(std::string&) {}
void PSUBSW(std::string&) {}
void PSUBUB(std::string&) {}
void PSUBUH(std::string&) {}
void PSUBUW(std::string&) {}
void PSUBW(std::string&) {}
void PXOR(std::string&) {}
void QFSRV(std::string&) {}
void RSQRT_S(std::string&) {}
void SB(std::string&) {}
void SDL(std::string&) {}
void SDR(std::string&) {}
void SH(std::string&) {}
void SLL(std::string&) {}
void SLLV(std::string&) {}
void SLT(std::string&) {}
void SLTI(std::string&) {}
void SLTIU(std::string&) {}
void SLTU(std::string&) {}
void SQ(std::string&) {}
void SQRT_S(std::string&) {}
void SRA(std::string&) {}
void SRAV(std::string&) {}
void SRL(std::string&) {}
void SRLV(std::string&) {}
void SUB(std::string&) {}
void SUB_S(std::string&) {}
void SUBA_S(std::string&) {}
void SUBU(std::string&) {}
void SW(std::string&) {}
void SWC1(std::string&) {}
void SWL(std::string&) {}
void SWR(std::string&) {}
void SYNC(std::string&) {}
void SYSCALL(std::string&) {}
void TEQ(std::string&) {}
void TEQI(std::string&) {}
void TGE(std::string&) {}
void TGEI(std::string&) {}
void TGEIU(std::string&) {}
void TGEU(std::string&) {}
void TLBP(std::string&) {}
void TLBR(std::string&) {}
void TLBWI(std::string&) {}
void TLBWR(std::string&) {}
void TLT(std::string&) {}
void TLTI(std::string&) {}
void TLTIU(std::string&) {}
void TLTU(std::string&) {}
void TNE(std::string&) {}
void TNEI(std::string&) {}
void XOR(std::string&) {}
void XORI(std::string&) {}
}}


namespace R5900 { namespace Dynarec { namespace OpcodeImpl {
void received() {}
void recompile() {}
void recompiled() {}
}}}


namespace R5900 { namespace Dynarec { namespace OpcodeImpl {
void recABS_S() {}
void recADD() {}
void recADD_S() {}
void recADDA_S() {}
void recADDI() {}
void recADDIU() {}
void recADDU() {}
void recAND() {}
void recANDI() {}
void recBC0F() {}
void recBC0FL() {}
void recBC0T() {}
void recBC0TL() {}
void recBC1F() {}
void recBC1FL() {}
void recBC1T() {}
void recBC1TL() {}
void recBEQ() {}
void recBEQL() {}
void recBGEZ() {}
void recBGEZAL() {}
void recBGEZALL() {}
void recBGEZL() {}
void recBGTZ() {}
void recBGTZL() {}
void recBLEZ() {}
void recBLEZL() {}
void recBLTZ() {}
void recBLTZAL() {}
void recBLTZALL() {}
void recBLTZL() {}
void recBNE() {}
void recBNEL() {}
void recC_EQ() {}
void recC_F() {}
void recC_LE() {}
void recC_LT() {}
void recCFC1() {}
void recCOP1_BC1() {}
void recCOP1_S() {}
void recCOP1_W() {}
void recCTC1() {}
void recCVT_S() {}
void recCVT_W() {}
void recDADD() {}
void recDADDI() {}
void recDADDIU() {}
void recDADDU() {}
void recDI() {}
void recDIV() {}
void recDIV_S() {}
void recDIV1() {}
void recDIVU() {}
void recDIVU1() {}
void recDSLL() {}
void recDSLL32() {}
void recDSLLV() {}
void recDSRA() {}
void recDSRA32() {}
void recDSRAV() {}
void recDSRL() {}
void recDSRL32() {}
void recDSRLV() {}
void recDSUB() {}
void recDSUBU() {}
void recEI() {}
void recERET() {}
void recJ() {}
void recJAL() {}
void recJALR() {}
void recJR() {}
void recLB() {}
void recLBU() {}
void recLD() {}
void recLDL() {}
void recLDR() {}
void recLH() {}
void recLHU() {}
void recLQ() {}
void recLQC2() {}
void recLUI() {}
void recLW() {}
void recLWC1() {}
void recLWL() {}
void recLWR() {}
void recLWU() {}
void recMADD() {}
void recMADD_S() {}
void recMADD1() {}
void recMADDA_S() {}
void recMADDU() {}
void recMADDU1() {}
void recMAX_S() {}
void recMFC0() {}
void recMFC1() {}
void recMFHI() {}
void recMFHI1() {}
void recMFLO() {}
void recMFLO1() {}
void recMIN_S() {}
void recMMI0() {}
void recMMI1() {}
void recMMI2() {}
void recMMI3() {}
void recMOV_S() {}
void recMOVN() {}
void recMOVZ() {}
void recMSUB_S() {}
void recMSUBA_S() {}
void recMTC0() {}
void recMTC1() {}
void recMTHI() {}
void recMTHI1() {}
void recMTLO() {}
void recMTLO1() {}
void recMUL_S() {}
void recMULA_S() {}
void recMULT() {}
void recMULT1() {}
void recMULTU() {}
void recMULTU1() {}
void recNEG_S() {}
void recNOR() {}
void recOR() {}
void recORI() {}
void recPABSH() {}
void recPABSW() {}
void recPADDB() {}
void recPADDH() {}
void recPADDSB() {}
void recPADDSH() {}
void recPADDSW() {}
void recPADDUB() {}
void recPADDUH() {}
void recPADDUW() {}
void recPADDW() {}
void recPADSBH() {}
void recPAND() {}
void recPCEQB() {}
void recPCEQH() {}
void recPCEQW() {}
void recPCGTB() {}
void recPCGTH() {}
void recPCGTW() {}
void recPCPYH() {}
void recPCPYLD() {}
void recPCPYUD() {}
void recPDIVBW() {}
void recPDIVUW() {}
void recPDIVW() {}
void recPEXCH() {}
void recPEXCW() {}
void recPEXEH() {}
void recPEXEW() {}
void recPEXT5() {}
void recPEXTLB() {}
void recPEXTLH() {}
void recPEXTLW() {}
void recPEXTUB() {}
void recPEXTUH() {}
void recPEXTUW() {}
void recPHMADH() {}
void recPHMSBH() {}
void recPINTEH() {}
void recPINTH() {}
void recPLZCW() {}
void recPMADDH() {}
void recPMADDUW() {}
void recPMADDW() {}
void recPMAXH() {}
void recPMAXW() {}
void recPMFHI() {}
void recPMFHL() {}
void recPMFLO() {}
void recPMINH() {}
void recPMINW() {}
void recPMSUBH() {}
void recPMSUBW() {}
void recPMTHI() {}
void recPMTHL() {}
void recPMTLO() {}
void recPMULTH() {}
void recPMULTUW() {}
void recPMULTW() {}
void recPNOR() {}
void recPOR() {}
void recPPAC5() {}
void recPPACB() {}
void recPPACH() {}
void recPPACW() {}
void recPREVH() {}
void recPROT3W() {}
void recPSLLH() {}
void recPSLLVW() {}
void recPSLLW() {}
void recPSRAH() {}
void recPSRAVW() {}
void recPSRAW() {}
void recPSRLH() {}
void recPSRLVW() {}
void recPSRLW() {}
void recPSUBB() {}
void recPSUBH() {}
void recPSUBSB() {}
void recPSUBSH() {}
void recPSUBSW() {}
void recPSUBUB() {}
void recPSUBUH() {}
void recPSUBUW() {}
void recPSUBW() {}
void recPXOR() {}
void recQFSRV() {}
void recRSQRT_S() {}
void recSB() {}
void recSDL() {}
void recSDR() {}
void recSH() {}
void recSLL() {}
void recSLLV() {}
void recSLT() {}
void recSLTI() {}
void recSLTIU() {}
void recSLTU() {}
void recSQ() {}
void recSQRT_S() {}
void recSRA() {}
void recSRAV() {}
void recSRL() {}
void recSRLV() {}
void recSUB() {}
void recSUB_S() {}
void recSUBA_S() {}
void recSUBU() {}
void recSW() {}
void recSWC1() {}
void recSWL() {}
void recSWR() {}
void recTLBP() {}
void recTLBR() {}
void recTLBWI() {}
void recTLBWR() {}
void recXOR() {}
void recXORI() {}
}}}


namespace R5900 { namespace Dynarec { namespace OpcodeImpl {
namespace MMI {
void recMMI0() {}
void recMMI1() {}
void recMMI2() {}
void recMMI3() {}
void recPABSH() {}
void recPABSW() {}
void recPADDB() {}
void recPADDH() {}
void recPADDSB() {}
void recPADDSH() {}
void recPADDSW() {}
void recPADDUB() {}
void recPADDUH() {}
void recPADDUW() {}
void recPADDW() {}
void recPADSBH() {}
void recPAND() {}
void recPCEQB() {}
void recPCEQH() {}
void recPCEQW() {}
void recPCGTB() {}
void recPCGTH() {}
void recPCGTW() {}
void recPCPYH() {}
void recPCPYLD() {}
void recPCPYUD() {}
void recPDIVBW() {}
void recPDIVUW() {}
void recPDIVW() {}
void recPEXCH() {}
void recPEXCW() {}
void recPEXEH() {}
void recPEXEW() {}
void recPEXT5() {}
void recPEXTLB() {}
void recPEXTLH() {}
void recPEXTLW() {}
void recPEXTUB() {}
void recPEXTUH() {}
void recPEXTUW() {}
void recPHMADH() {}
void recPHMSBH() {}
void recPINTEH() {}
void recPINTH() {}
void recPLZCW() {}
void recPMADDH() {}
void recPMADDUW() {}
void recPMADDW() {}
void recPMAXH() {}
void recPMAXW() {}
void recPMFHI() {}
void recPMFHL() {}
void recPMFLO() {}
void recPMINH() {}
void recPMINW() {}
void recPMSUBH() {}
void recPMSUBW() {}
void recPMTHI() {}
void recPMTHL() {}
void recPMTLO() {}
void recPMULTH() {}
void recPMULTUW() {}
void recPMULTW() {}
void recPNOR() {}
void recPOR() {}
void recPPAC5() {}
void recPPACB() {}
void recPPACH() {}
void recPPACW() {}
void recPREVH() {}
void recPROT3W() {}
void recPSLLH() {}
void recPSLLVW() {}
void recPSLLW() {}
void recPSRAH() {}
void recPSRAVW() {}
void recPSRAW() {}
void recPSRLH() {}
void recPSRLVW() {}
void recPSRLW() {}
void recPSUBB() {}
void recPSUBH() {}
void recPSUBSB() {}
void recPSUBSH() {}
void recPSUBSW() {}
void recPSUBUB() {}
void recPSUBUH() {}
void recPSUBUW() {}
void recPSUBW() {}
void recPXOR() {}
void recQFSRV() {}
}
namespace COP0 {
void recBC0F() {}
void recBC0FL() {}
void recBC0T() {}
void recBC0TL() {}
void recDI() {}
void recEI() {}
void recERET() {}
void recMFC0() {}
void recMTC0() {}
void recTLBP() {}
void recTLBR() {}
void recTLBWI() {}
void recTLBWR() {}
}
namespace COP1 {
void recABS_S() {}
void recADD_S() {}
void recADDA_S() {}
void recBC1F() {}
void recBC1FL() {}
void recBC1T() {}
void recBC1TL() {}
void recC_EQ() {}
void recC_F() {}
void recC_LE() {}
void recC_LT() {}
void recCFC1() {}
void recCOP1_BC1() {}
void recCOP1_S() {}
void recCOP1_W() {}
void recCTC1() {}
void recCVT_S() {}
void recCVT_W() {}
void recDIV_S() {}
void recMADD_S() {}
void recMADDA_S() {}
void recMAX_S() {}
void recMFC1() {}
void recMIN_S() {}
void recMOV_S() {}
void recMSUB_S() {}
void recMSUBA_S() {}
void recMTC1() {}
void recMUL_S() {}
void recMULA_S() {}
void recNEG_S() {}
void recRSQRT_S() {}
void recSQRT_S() {}
void recSUB_S() {}
void recSUBA_S() {}
}
namespace COP2 {

}
}}}


#include "SaveState.h"

void SaveStateBase::InputRecordingFreeze() {}
void SysPluginBindings::McdNextFrame(uint, uint) {}
const PluginInfo tbl_PluginInfo[PluginId_Count] = {};

namespace Exception {
wxString SaveStateLoadError::FormatDiagnosticMessage() const { return L"SaveStateLoadError"; }
wxString SaveStateLoadError::FormatDisplayMessage() const { return L"SaveStateLoadError"; }
}

bool SysPluginBindings::McdReIndex(uint, uint, const wxString&) { return false; }
SysPluginBindings SysPlugins;

bool SysPluginBindings::McdIsPresent(uint, uint) { return false; }
void SysPluginBindings::McdGetSizeInfo(uint, uint, PS2E_McdSizeInfo&) {}
bool SysPluginBindings::McdIsPSX(uint, uint) { return false; }
void SysPluginBindings::McdRead(uint, uint, u8*, u32, int) {}
void SysPluginBindings::McdSave(uint, uint, const u8*, u32, int) {}
void SysPluginBindings::McdEraseBlock(uint, uint, u32) {}
u64 SysPluginBindings::McdGetCRC(uint, uint) { return 0; }
extern "C" void CALLBACK PADsetSlot(u8, u8) {}



#include "CDVD/CDVDaccess.h"
#include "Vif_Unpack.h"
#include "newVif.h"

bool SymbolMap::LoadNocashSym(const char*) { return false; }
void SymbolMap::UpdateActiveSymbols() {}

CDVD_API* CDVD = &CDVDapi_Iso;

extern "C" void CALLBACK GSreadFIFO2(u64* pMem, int) { if (pMem) *pMem = 0; }

__aligned16 nVifStruct nVif[2] = {};
__aligned16 const u8 nVifT[16] = {};
template<int idx> int nVifUnpack(const u8*) { return 0; }
template int nVifUnpack<0>(const u8*);
template int nVifUnpack<1>(const u8*);

void vtlb_dynarec_init() {}


CDVD_API CDVDapi_Plugin = {};

extern "C" {
u32 CALLBACK SPU2ReadMemAddr(int) { return 0; }
void CALLBACK SPU2WriteMemAddr(int, u32) {}
u8 CALLBACK USBread8(u32) { return 0; }
u16 CALLBACK USBread16(u32) { return 0; }
u32 CALLBACK USBread32(u32) { return 0; }
void CALLBACK USBwrite8(u32, u8) {}
void CALLBACK USBwrite16(u32, u16) {}
void CALLBACK USBwrite32(u32, u32) {}
}

#include <wx/stream.h>
#include "Utilities/pxStreams.h"
pxStreamBase::pxStreamBase(const wxString& filename) : m_filename(filename) {}
bool pxStreamBase::IsOk() const { return false; }
pxInputStream::pxInputStream(const wxString& filename, wxInputStream* stream) : pxStreamBase(filename), m_stream_in(stream) {}


wxFileOffset pxStreamBase::Length() const { return 0; }
void pxInputStream::Read(void*, size_t) {}
wxStreamBase* pxInputStream::GetWxStreamBase() const { return nullptr; }
wxFileOffset pxInputStream::Tell() const { return 0; }
wxFileOffset pxInputStream::Seek(wxFileOffset, wxSeekMode) { return 0; }

extern "C" {
u32 CALLBACK FWread32(u32) { return 0; }
void CALLBACK FWwrite32(u32, u32) {}
void CALLBACK SPU2interruptDMA4() {}
void CALLBACK SPU2interruptDMA7() {}
void CALLBACK SPU2readDMA4Mem(u16*, int) {}
void CALLBACK SPU2readDMA7Mem(u16*, int) {}
void CALLBACK SPU2writeDMA4Mem(u16*, int) {}
void CALLBACK SPU2writeDMA7Mem(u16*, int) {}
}

SysCorePlugins::SysCorePlugins() {}
bool SysCorePlugins::AreLoaded() const { return true; }

SysCoreThread::SysCoreThread() {}

extern "C" {
void CALLBACK DEV9readDMA8Mem(u32*, int) {}
void CALLBACK DEV9writeDMA8Mem(u32*, int) {}
}

void recMicroVU0::Reserve() {}
void recMicroVU0::Shutdown() noexcept {}
void recMicroVU0::Reset() {}
void recMicroVU0::Execute(u32) {}
void recMicroVU0::Clear(u32, u32) {}
void recMicroVU0::Vsync() noexcept {}
uint recMicroVU0::GetCacheReserve() const { return 0; }
void recMicroVU0::SetCacheReserve(uint) const {}

void recMicroVU1::Reserve() {}
void recMicroVU1::Shutdown() noexcept {}
void recMicroVU1::Reset() {}
void recMicroVU1::Execute(u32) {}
void recMicroVU1::Clear(u32, u32) {}
void recMicroVU1::Vsync() noexcept {}
void recMicroVU1::ResumeXGkick() {}
uint recMicroVU1::GetCacheReserve() const { return 0; }
void recMicroVU1::SetCacheReserve(uint) const {}

SysCorePlugins::~SysCorePlugins() {}
void SysCorePlugins::Load(PluginsEnum_t, const wxString&) {}
void SysCorePlugins::Load(const wxString (&)[PluginId_Count]) {}
void SysCorePlugins::Unload() {}
void SysCorePlugins::Unload(PluginsEnum_t) {}
bool SysCorePlugins::Init() { return true; }
void SysCorePlugins::Init(PluginsEnum_t) {}
void SysCorePlugins::Shutdown(PluginsEnum_t) {}
bool SysCorePlugins::Shutdown() { return true; }
void SysCorePlugins::Open() {}
void SysCorePlugins::Open(PluginsEnum_t) {}
void SysCorePlugins::Close(PluginsEnum_t) {}
void SysCorePlugins::Close() {}
bool SysCorePlugins::IsOpen(PluginsEnum_t) const { return true; }
bool SysCorePlugins::IsInitialized(PluginsEnum_t) const { return true; }
bool SysCorePlugins::IsLoaded(PluginsEnum_t) const { return true; }
size_t SysCorePlugins::GetFreezeSize(PluginsEnum_t) { return 0; }
void SysCorePlugins::FreezeOut(PluginsEnum_t, void*) {}
void SysCorePlugins::FreezeOut(PluginsEnum_t, pxOutputStream&) {}
void SysCorePlugins::FreezeIn(PluginsEnum_t, pxInputStream&) {}
void SysCorePlugins::Freeze(PluginsEnum_t, SaveStateBase&) {}
bool SysCorePlugins::DoFreeze(PluginsEnum_t, int, freezeData*) { return true; }
bool SysCorePlugins::KeyEvent(const keyEvent&) { return false; }
void SysCorePlugins::Configure(PluginsEnum_t) {}
void SysCorePlugins::SetSettingsFolder(const wxString&) {}
void SysCorePlugins::SetLogFolder(const wxString&) {}
void SysCorePlugins::SendSettingsFolder() {}
void SysCorePlugins::SendLogFolder() {}
bool SysCorePlugins::NeedsClose() const { return false; }
bool SysCorePlugins::NeedsOpen() const { return false; }
bool SysCorePlugins::NeedsShutdown() const { return false; }
bool SysCorePlugins::NeedsInit() const { return false; }
bool SysCorePlugins::NeedsLoad() const { return false; }
bool SysCorePlugins::NeedsUnload() const { return false; }
bool SysCorePlugins::OpenPlugin_GS() { return true; }
bool SysCorePlugins::OpenPlugin_CDVD() { return true; }
bool SysCorePlugins::OpenPlugin_PAD() { return true; }
bool SysCorePlugins::OpenPlugin_SPU2() { return true; }
bool SysCorePlugins::OpenPlugin_DEV9() { return true; }
bool SysCorePlugins::OpenPlugin_USB() { return true; }
bool SysCorePlugins::OpenPlugin_FW() { return true; }
bool SysCorePlugins::OpenPlugin_Mcd() { return true; }
void SysCorePlugins::ClosePlugin_GS() {}
void SysCorePlugins::ClosePlugin_CDVD() {}
void SysCorePlugins::ClosePlugin_PAD() {}
void SysCorePlugins::ClosePlugin_SPU2() {}
void SysCorePlugins::ClosePlugin_DEV9() {}
void SysCorePlugins::ClosePlugin_USB() {}
void SysCorePlugins::ClosePlugin_FW() {}
void SysCorePlugins::ClosePlugin_Mcd() {}

SysCoreThread::~SysCoreThread() {}
void SysCoreThread::OnResumeReady() {}
void SysCoreThread::Reset() {}
void SysCoreThread::ResetQuick() {}
void SysCoreThread::Cancel(bool) {}
bool SysCoreThread::Cancel(const wxTimeSpan&) { return true; }
bool SysCoreThread::StateCheckInThread() { return true; }
void SysCoreThread::VsyncInThread() {}
void SysCoreThread::GameStartingInThread() {}
void SysCoreThread::ApplySettings(const Pcsx2Config&) {}
void SysCoreThread::UploadStateCopy(const VmStateBuffer&) {}
void SysCoreThread::SetElfOverride(const wxString&) {}

void SysCoreThread::DoCpuExecute() {}
void SysCoreThread::DoCpuReset() {}
void SysCoreThread::ExecuteTaskInThread() {}
void SysCoreThread::OnCleanupInThread() {}
void SysCoreThread::OnResumeInThread(bool) {}
void SysCoreThread::OnStart() {}
void SysCoreThread::OnSuspendInThread() {}
void SysCoreThread::Start() {}



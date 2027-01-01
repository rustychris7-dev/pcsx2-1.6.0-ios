#include "pcsx2_ios_bridge.h"
#include "Config.h"
#include "System.h"
#include "CDVD/CDVDaccess.h"
#include "Memory.h"
#include "R5900.h"
#include "R3000A.h"
typedef void (*Fnptr_Void)();
#include "VUmicro.h"
#include "Hw.h"
#include "Counters.h"
#include "IopHw.h"
#include "IopMem.h"
#include <cstdio>
#include <cstring>
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <chrono>
#include <dirent.h>

uint16_t g_ios_pad_mask = 0;
uint8_t g_ios_lx = 128, g_ios_ly = 128, g_ios_rx = 128, g_ios_ry = 128;

static std::string g_bios_dir, g_cfg_dir, g_iso_path;
static std::vector<uint32_t> g_fb(640 * 448, 0xFF181824);
static std::atomic<bool> g_core_running(false);
static std::atomic<int> g_boot_step(0);
static std::thread g_emu_thread;
static SysAllocVM* g_vm_alloc = nullptr;
static bool g_vm_ready = false;
static uint32_t g_frame_tick = 0;

static std::string FindFirstBios(const std::string& dir) {
DIR* d = opendir(dir.c_str());
if (!d) return "";
struct dirent* ent;
while ((ent = readdir(d)) != nullptr) {
std::string n = ent->d_name;
if (n.size() > 4 && (n.substr(n.size() - 4) == ".bin" || n.substr(n.size() - 4) == ".BIN" || n.substr(n.size() - 4) == ".rom")) {
closedir(d);
return dir + "/" + n;
}
}
closedir(d);
return "";
}

int pcsx2_ios_init(const char* bios_dir, const char* cfg_dir) {
g_bios_dir = bios_dir ? bios_dir : "";
g_cfg_dir = cfg_dir ? cfg_dir : "";
return 0;
}

int pcsx2_ios_boot_iso(const char* iso_path) {
std::string biosFile = FindFirstBios(g_bios_dir);
if (biosFile.empty()) return -1;
g_iso_path = iso_path ? iso_path : "";

auto& cfg = const_cast<Pcsx2Config&>(EmuConfig);
cfg.Cpu.Recompiler.EnableEE = false;
cfg.Cpu.Recompiler.EnableIOP = false;
cfg.Cpu.Recompiler.EnableVU0 = false;
cfg.Cpu.Recompiler.EnableVU1 = false;
cfg.BiosFilename = wxString(biosFile.c_str());
static InterpVU0 s_vu0_interp; static InterpVU1 s_vu1_interp; Cpu = &intCpu; CpuVU0 = &s_vu0_interp; CpuVU1 = &s_vu1_interp; psxCpu = &psxInt;

g_boot_step = 1;
if (!g_vm_ready) {
extern void vtlb_Init();
extern void vtlb_Core_Alloc();
extern void vtlb_Alloc_Ppmap(); vtlb_Reset(); psxMemReset(); extern void vtlb_Alloc_Ppmap(); extern void psxMemReset();
vtlb_Core_Alloc();
vtlb_Init();
if (!g_vm_alloc) g_vm_alloc = new SysAllocVM();
GetVmMemory().ReserveAll();
GetVmMemory().CommitAll();
if (!eeMem) return -3;
g_boot_step = 2;
memBindConditionalHandlers();
vtlb_Alloc_Ppmap(); vtlb_Reset(); psxMemReset();
g_vm_ready = true;
}

if (!g_core_running.exchange(true)) {
g_emu_thread = std::thread([biosFile]() {
std::this_thread::sleep_for(std::chrono::milliseconds(400));
g_boot_step = 3;
// Skip CDVDsys_SetFile during initial BIOS boot
std::this_thread::sleep_for(std::chrono::milliseconds(400));
g_boot_step = 4;
if (FILE* bf = fopen(biosFile.c_str(), "rb")) {
memset(eeMem->ROM, 0, Ps2MemSize::Rom);
fread(eeMem->ROM, 1, Ps2MemSize::Rom, bf);
fclose(bf);
}
std::this_thread::sleep_for(std::chrono::milliseconds(400));
g_boot_step = 5;
memset(&cpuRegs, 0, sizeof(cpuRegs));
memset(&fpuRegs, 0, sizeof(fpuRegs));
memset(tlb, 0, sizeof(tlb));
cpuRegs.pc = 0xbfc00000;
cpuRegs.CP0.n.Config = 0x440;
cpuRegs.CP0.n.Status.val = 0x70400004;
cpuRegs.CP0.n.PRid = 0x00002e20;
fpuRegs.fprc[0] = 0x00002e30;
fpuRegs.fprc[31] = 0x01000001;
g_nextEventCycle = cpuRegs.cycle + 4;
EEsCycle = 0;
EEoCycle = cpuRegs.cycle;
extern void pgifInit(); g_boot_step = 51;
pgifInit();
hwReset();
std::this_thread::sleep_for(std::chrono::milliseconds(300));
g_boot_step = 52;
rcntInit();
std::this_thread::sleep_for(std::chrono::milliseconds(300));
g_boot_step = 53;
psxReset();
std::this_thread::sleep_for(std::chrono::milliseconds(300));
g_boot_step = 54;
extern void Deci2Reset();
Deci2Reset();
std::this_thread::sleep_for(std::chrono::milliseconds(300));
std::this_thread::sleep_for(std::chrono::milliseconds(400));
g_boot_step = 6;
while (g_core_running.load()) {
intCpu.Execute();
}
});
g_emu_thread.detach();
}
return g_boot_step.load();
}

int pcsx2_ios_run_frame(void) {
g_frame_tick++;
int s = g_boot_step.load();
uint32_t c = (s >= 6) ? (0xFF2050A0 + ((g_frame_tick & 0x1F) << 8)) : (0xFF202030 + (s * 0x18) + (g_frame_tick & 0x1F));
std::fill(g_fb.begin(), g_fb.end(), c);
return s;
}

int pcsx2_ios_get_framebuffer(pcsx2_ios_framebuffer* out_fb) {
if (!out_fb) return -1;
out_fb->data = reinterpret_cast<const uint8_t*>(g_fb.data());
out_fb->width = 640; out_fb->height = 448; out_fb->pitch = 640 * 4;
return 0;
}




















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
#include "IopHw.h"
#include "IopMem.h"
extern void memMapPhy();
extern void memMapVUmicro();
extern void memMapKernelMem();
extern void memMapSupervisorMem();
extern void memMapUserMem();
extern void memSetKernelMode();
#include <cstdio>
#include <cstring>
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <chrono>
#include <dirent.h>

extern void rcntInit();
extern void pgifInit();
extern void Deci2Reset();
extern void vtlb_Init();
extern void vtlb_Core_Alloc();
extern void vtlb_Alloc_Ppmap();
extern void vtlb_Reset();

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

static InterpVU0 s_vu0_interp;
static InterpVU1 s_vu1_interp;
Cpu = &intCpu;
CpuVU0 = &s_vu0_interp;
CpuVU1 = &s_vu1_interp;
psxCpu = &psxInt;

g_boot_step = 1;
if (!g_core_running.exchange(true)) {
g_emu_thread = std::thread([biosFile]() {
if (!g_vm_ready) {
std::this_thread::sleep_for(std::chrono::milliseconds(250));
g_boot_step = 11;
vtlb_Core_Alloc(); vtlb_Alloc_Ppmap(); if (!g_vm_alloc) g_vm_alloc = new SysAllocVM();
GetVmMemory().ReserveAll();
GetVmMemory().CommitAll();
if (!eeMem) { g_boot_step = -3; g_core_running = false; return; }

std::this_thread::sleep_for(std::chrono::milliseconds(250));
g_boot_step = 12;
memBindConditionalHandlers(); memMapPhy(); memMapVUmicro(); memMapKernelMem(); memMapSupervisorMem(); memMapUserMem();
memSetKernelMode();
g_vm_ready = true;
}

std::this_thread::sleep_for(std::chrono::milliseconds(250));
g_boot_step = 4;
if (FILE* bf = fopen(biosFile.c_str(), "rb")) {
memset(eeMem->ROM, 0, Ps2MemSize::Rom);
fread(eeMem->ROM, 1, Ps2MemSize::Rom, bf);
fclose(bf);
}

std::this_thread::sleep_for(std::chrono::milliseconds(250));
g_boot_step = 51;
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
pgifInit();
hwReset(); CpuVU0->Reset(); CpuVU1->Reset();
std::this_thread::sleep_for(std::chrono::milliseconds(300));

g_boot_step = 52;
rcntInit();
std::this_thread::sleep_for(std::chrono::milliseconds(300));

g_boot_step = 53;
psxReset();
std::this_thread::sleep_for(std::chrono::milliseconds(300));

g_boot_step = 54;
Deci2Reset();
std::this_thread::sleep_for(std::chrono::milliseconds(300));

std::this_thread::sleep_for(std::chrono::milliseconds(250));
g_boot_step = 61; volatile uint32_t first_op = memRead32(0xbfc00000); (void)first_op; std::this_thread::sleep_for(std::chrono::milliseconds(250)); for (int i = 0; i < 64; ++i) {
g_boot_step = 100 + i;
intCpu.Step();
std::this_thread::sleep_for(std::chrono::milliseconds(30));
}
g_boot_step = 6;
while (g_core_running.load()) {
intCpu.Execute();
}
});
g_emu_thread.detach();
}
return 1;
}

int pcsx2_ios_run_frame(void) {
g_frame_tick++;
int s = g_boot_step.load();
uint32_t c = (s == 6) ? (0xFF2050A0 + ((g_frame_tick & 0x1F) << 8)) : (0xFF202030 + ((s & 0xF) * 0x10) + (g_frame_tick & 0x1F));
std::fill(g_fb.begin(), g_fb.end(), c);
return s;
}

int pcsx2_ios_get_framebuffer(pcsx2_ios_framebuffer* out_fb) {
if (!out_fb) return -1;
out_fb->data = reinterpret_cast<const uint8_t*>(g_fb.data());
out_fb->width = 640; out_fb->height = 448; out_fb->pitch = 640 * 4;
return 0;
}












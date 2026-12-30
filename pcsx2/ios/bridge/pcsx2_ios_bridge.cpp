#include "pcsx2_ios_bridge.h"

#include <atomic>
#include <mutex>
#include <string>
#include <vector>
#include <cstring>

namespace {
std::mutex g_mu;
std::string g_bios_dir;
std::string g_settings_dir;
std::string g_iso_path;
std::atomic<bool> g_initialized{false};
std::atomic<bool> g_running{false};
std::atomic<uint32_t> g_buttons{0};
std::atomic<float> g_lx{0}, g_ly{0}, g_rx{0}, g_ry{0};
std::vector<uint8_t> g_fb;
uint32_t g_fb_w = 640;
uint32_t g_fb_h = 480;
}

extern \"C\" {

int pcsx2_ios_init(const char* bios_dir, const char* settings_dir) {
    std::lock_guard<std::mutex> lock(g_mu);
    g_bios_dir = bios_dir ? bios_dir : \"\";
    g_settings_dir = settings_dir ? settings_dir : \"\";
    g_fb.assign(g_fb_w * g_fb_h * 4, 0);
    // Minimal bring-up placeholder: real PCSX2 subsystem init is wired incrementally.
    // The bridge exists to provide a stable C ABI for the iOS host app and static linking.
    g_initialized = true;
    return 0;
}

int pcsx2_ios_boot_iso(const char* iso_path) {
    std::lock_guard<std::mutex> lock(g_mu);
    if (!g_initialized.load()) return -1;
    g_iso_path = iso_path ? iso_path : \"\";
    if (g_iso_path.empty()) return -2;
    // Placeholder: store ISO path; core boot wiring is added with full host integration.
    g_running = true;
    return 0;
}

int pcsx2_ios_run_frame(void) {
    if (!g_initialized.load() || !g_running.load()) return -1;
    // Placeholder frame: produce a deterministic dark frame so the Metal pipeline can render.
    std::lock_guard<std::mutex> lock(g_mu);
    if (g_fb.size() != g_fb_w * g_fb_h * 4) g_fb.assign(g_fb_w * g_fb_h * 4, 0);
    // Animate a simple moving bar to confirm frame updates.
    static uint32_t t = 0;
    t++;
    for (uint32_t y = 0; y < g_fb_h; ++y) {
        for (uint32_t x = 0; x < g_fb_w; ++x) {
            uint8_t* px = &g_fb[(y * g_fb_w + x) * 4];
            px[0] = (uint8_t)((x + t) & 0xFF);
            px[1] = (uint8_t)((y + t / 2) & 0xFF);
            px[2] = 0x30;
            px[3] = 0xFF;
        }
    }
    return 0;
}

int pcsx2_ios_get_framebuffer(pcsx2_ios_framebuffer* out_fb) {
    if (!out_fb) return -1;
    std::lock_guard<std::mutex> lock(g_mu);
    if (g_fb.empty()) return -2;
    out_fb->data = g_fb.data();
    out_fb->width = g_fb_w;
    out_fb->height = g_fb_h;
    out_fb->pitch = g_fb_w * 4;
    return 0;
}

size_t pcsx2_ios_read_audio(int16_t* dst, size_t max_frames) {
    if (!dst || max_frames == 0) return 0;
    // Silence placeholder.
    std::memset(dst, 0, max_frames * 2 * sizeof(int16_t));
    return max_frames;
}

void pcsx2_ios_set_buttons(uint32_t buttons, float lx, float ly, float rx, float ry) {
    g_buttons.store(buttons, std::memory_order_relaxed);
    g_lx.store(lx, std::memory_order_relaxed);
    g_ly.store(ly, std::memory_order_relaxed);
    g_rx.store(rx, std::memory_order_relaxed);
    g_ry.store(ry, std::memory_order_relaxed);
}

void pcsx2_ios_shutdown(void) {
    std::lock_guard<std::mutex> lock(g_mu);
    g_running = false;
    g_initialized = false;
    g_iso_path.clear();
    g_fb.clear();
}

} // extern \"C\"
#pragma once
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct pcsx2_ios_framebuffer {
    const void* data;   // RGBA8888 pixels
    uint32_t width;
    uint32_t height;
    uint32_t pitch;     // bytes per row
} pcsx2_ios_framebuffer;

int pcsx2_ios_init(const char* bios_dir, const char* settings_dir);
int pcsx2_ios_boot_iso(const char* iso_path);
int pcsx2_ios_run_frame(void);
int pcsx2_ios_get_framebuffer(pcsx2_ios_framebuffer* out_fb);
size_t pcsx2_ios_read_audio(int16_t* dst, size_t max_frames);
void pcsx2_ios_set_buttons(uint32_t buttons, float lx, float ly, float rx, float ry);
void pcsx2_ios_shutdown(void);

#ifdef __cplusplus
}
#endif
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 vram_reserve(s32 *p, s32 n);
extern void palette_build_inverse_alpha(u8 *arg0);
extern void screen_region_build_blur_list(void);
extern s32 screen_effects_init_flags;
extern s32 screen_region_clut_address;
extern s32 vram_frame_buffer_address[];
extern s32 screen_capture_buffer_256;
extern s32 screen_region_source_address;
extern s32 screen_region_blur_buffer;
s32 inverse_alpha_palette_index = 0;

// Allocates three buffers, builds the identity byte table and sets flag bit 2.
void screen_region_effect_init(void) {
    u8 buf[256];
    s32 base;
    s32 i;
    u8 *p;

    base = 0x37E000;
    screen_region_blur_buffer = vram_reserve(&base, 0x40000);
    screen_capture_buffer_256 = vram_reserve(&base, 0x40000);
    screen_region_clut_address = vram_reserve(&base, 0x400);
    screen_region_source_address = vram_frame_buffer_address[0];
    screen_region_build_blur_list();
    inverse_alpha_palette_index = 0;
    i = 255;
    p = &buf[255];
    do {
        *p = i;
        i--;
        p--;
    } while (i >= 0);
    palette_build_inverse_alpha(buf);
    screen_effects_init_flags |= 2;
}

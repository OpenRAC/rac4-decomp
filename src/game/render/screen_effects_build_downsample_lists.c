#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 screen_effects_init_flags;
extern s32 blur_small_buffer;
extern s32 D_0021DEE0;
extern s32 screen_effect_source_address;
extern s32 screen_copy_buffer_256;
extern s32 blur_pong_buffer;
extern s32 blur_ping_buffer;
extern s32 D_0021DEF8;
extern s32 screen_buffer_fill_list_size;
extern s32 screen_downsample_list_size;
extern s32 screen_upscale_list_size;
extern s32 screen_effect_clut_address;
extern s32 screen_buffer_fill_data_size;
extern s32 screen_downsample_data_size;
extern s32 screen_upscale_data_size;
extern s32 screen_effect_ramp_clut[];
extern s32 vram_layout[];
extern u8 D_0020E300[];
extern u8 D_0020E400[];
extern u8 blur_overlay_downsample_list[];

s32 vram_reserve(s32 *, s32);
void flush_cache(s32);
void screen_effects_add_buffer_fill(u8 **, s32 *);
void screen_effects_add_downsample_passes(u8 **, s32 *);
void screen_effects_add_upscale_passes(u8 **, s32 *);

// Sets four fixed addresses, takes three 0x40000-byte blocks from 0x378000,
// fills a 256-entry table and runs three setup routines on their buffers.
void screen_effects_build_downsample_lists(void) {
    s32 base;
    u8 *p;
    s32 n;
    s32 i;
    s32 v;
    s32 w;

    v = 0x3F8000;
    blur_small_buffer = v;
    D_0021DEE0 = 0x3FC000;
    screen_effect_clut_address = 0x3FE000;
    D_0021DEF8 = 0x400000;
    v = 0x378000;
    base = v;
    screen_copy_buffer_256 = vram_reserve(&base, 0x40000);
    base = v;
    blur_pong_buffer = vram_reserve(&base, 0x40000);
    blur_ping_buffer = vram_reserve(&base, 0x40000);
    for (i = 0; i < 0x100; i++) {
        w = (i & 0xE7) | ((i & 8) << 1) | ((i & 0x10) >> 1);
        if (w < 0x80) {
            screen_effect_ramp_clut[i] = 0;
        } else {
            screen_effect_ramp_clut[i] = (w - 0x7F) << 24;
        }
    }
    flush_cache(0);
    p = D_0020E300;
    screen_effect_source_address = vram_layout[1];
    n = 0;
    screen_effects_add_buffer_fill(&p, &n);
    screen_buffer_fill_list_size = p - D_0020E300;
    screen_buffer_fill_data_size = n;
    p = D_0020E400;
    n = 0;
    screen_effects_add_downsample_passes(&p, &n);
    screen_downsample_list_size = p - D_0020E400;
    screen_downsample_data_size = n;
    p = blur_overlay_downsample_list;
    n = 0;
    screen_effects_add_upscale_passes(&p, &n);
    screen_effects_init_flags |= 1;
    screen_upscale_list_size = p - blur_overlay_downsample_list;
    screen_upscale_data_size = n;
}

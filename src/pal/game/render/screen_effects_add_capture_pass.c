#include "common.h"
#include "vu0.h"
#include "pal/command_buffer.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    char pad[0x34];
    s32 region_left;
    s32 region_top;
    s32 region_right;
    s32 region_bottom;
    f32 scale_x;
    f32 scale_y;
} ScreenEffectsConfig;

extern s32 screen_effect_width;
extern s32 screen_effect_height;
extern s32 screen_effect_source_address;
extern s32 screen_copy_buffer_256;
extern ScreenEffectsConfig screen_effects_config;
extern s32 vu1_rect_program_entry;

s32 screen_capture_color_red = 0x80;
s32 screen_capture_color_green = 0x80;
s32 screen_capture_color_blue = 0x80;
s32 screen_capture_color_alpha = 0x80;

extern void vif_add_textured_rect_strips(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Takes the log2 of `screen_effect_width` and `screen_effect_height` with plzcw, emits a GIF packet built from `screen_effect_source_address`, `screen_copy_buffer_256`
 * and the four values `screen_capture_color_red`..`screen_capture_color_alpha`, adds 7 to *n and calls `vif_add_textured_rect_strips` with fields of
 * `screen_effects_config`. */
void screen_effects_add_capture_pass(PalCommandCursor *p, s32 *n)
{
    u64 **q = &p->pairs;
    s32 log_w;
    s32 log_h;

    *(*q)++ = (u64)(*n | 0x64078000) << 32;
    *(*q)++ = 0x118B400000008006ULL;
    if (screen_effect_width & (screen_effect_width - 1)) {
        log_w = 31 - plzcw_asm(screen_effect_width);
    } else {
        log_w = 30 - plzcw_asm(screen_effect_width);
    }
    if (screen_effect_height & (screen_effect_height - 1)) {
        log_h = 31 - plzcw_asm(screen_effect_height);
    } else {
        log_h = 30 - plzcw_asm(screen_effect_height);
    }
    *(*q)++ = (u64)(screen_effect_source_address >> 8) | ((u64)(screen_effect_width >> 6) << 14) | ((u64)log_w << 26) | ((u64)log_h << 30) |
              ((u64)1 << 34);
    *(*q)++ = (screen_copy_buffer_256 >> 13) | 0x40000;
    *(*q)++ = 0xFF000000FF0000ULL;
    *(*q)++ = 0x30802;
    *(*q)++ = 0x8000000088ULL;
    *(*q)++ = screen_capture_color_red | ((u64)screen_capture_color_green << 8) | ((u64)screen_capture_color_blue << 16) |
              ((u64)screen_capture_color_alpha << 24);
    *(*q)++ = (u32)(*n | 0x72078000) | 0x414D070E00000000ULL;
    *(*q)++ = ((u64)(u32)(((s32)&vu1_rect_program_entry >> 3) | 0x14000000) << 32) | 0x14348;
    *n += 7;
    vif_add_textured_rect_strips(p, n, 0x98, 0x98, screen_effects_config.region_left << 4, screen_effects_config.region_top << 4,
                  ((s32)(screen_effects_config.scale_x * 256.0f) << 4) + 0x98, ((s32)(screen_effects_config.scale_y * 256.0f) << 4) + 0x98,
                  screen_effects_config.region_right << 4, screen_effects_config.region_bottom << 4, 0);
}

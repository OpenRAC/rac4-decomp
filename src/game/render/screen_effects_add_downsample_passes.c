#include "common.h"

#include "pal/command_buffer.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x44];
    f32 scale_x;
    f32 scale_y;
} ScreenEffectsConfig;

extern ScreenEffectsConfig screen_effects_config;
extern s32 blur_small_buffer;
extern s32 screen_copy_buffer_256;
extern s32 blur_pong_buffer;
extern s32 blur_ping_buffer;
extern s32 screen_effect_clut_address;
extern u8 vu1_rect_program_entry;

void vif_draw_indexed_rect(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void vif_draw_direct_color_rect(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32);
void vif_scale_texture_to_target(s32, s32, s32, s32, s32, s32, s32, s32);
void vif_copy_buffer_128(s32, s32, s32, s32);
void vif_copy_buffer_64(s32, s32, s32, s32);
void vif_draw_color_rect(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vif_blur_four_samples(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                   s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Write a 10-doubleword packet, then run the passes over the `screen_copy_buffer_256`, `blur_ping_buffer`, `blur_pong_buffer` and `blur_small_buffer` buffers. */
void screen_effects_add_downsample_passes(PalCommandCursor *p, s32 *n) {
    u64 **q = &p->pairs;
    s32 y = (s32)(screen_effects_config.scale_x * 256.0f) << 4;
    s32 x = (s32)(screen_effects_config.scale_y * 256.0f) << 4;

    vif_draw_indexed_rect(p, n, screen_copy_buffer_256, 0x100, 0x100, 0, 0, y, x, 0xFFFFFF, screen_effect_clut_address);
    vif_draw_direct_color_rect(p, n, screen_copy_buffer_256, 0x100, 0x100, 0, 0, y, x);
    *(*q)++ = (u64)(*n | 0x64068000) << 32;
    *(*q)++ = 0x1000000000008005ULL;
    *(*q)++ = 0xA0000000A0ULL;
    *(*q)++ = 0x100000000ULL;
    *(*q)++ = 0x60;
    *(*q)++ = 5;
    *(*q)++ = 0x30802;
    *(*q)++ = 0x154F190E00000000ULL | (u32)(*n | 0x72068000);
    *(*q)++ = ((u64)(((s32)&vu1_rect_program_entry >> 3) | 0x14000000) << 32) | 0x4809;
    *(*q)++ = 0;
    *n += 6;
    vif_scale_texture_to_target((s32)p, (s32)n, screen_copy_buffer_256, 0x100, 0x100, blur_ping_buffer, 0x80, 0x80);
    vif_copy_buffer_128((s32)p, (s32)n, blur_ping_buffer, blur_pong_buffer);
    vif_scale_texture_to_target((s32)p, (s32)n, blur_pong_buffer, 0x80, 0x80, blur_ping_buffer, 0x40, 0x40);
    vif_copy_buffer_64((s32)p, (s32)n, blur_ping_buffer, blur_pong_buffer);
    vif_copy_buffer_64((s32)p, (s32)n, blur_ping_buffer, blur_pong_buffer);
    vif_copy_buffer_64((s32)p, (s32)n, blur_ping_buffer, blur_pong_buffer);
    vif_draw_color_rect(p, n, blur_pong_buffer, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    vif_draw_color_rect(p, n, blur_small_buffer, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    vif_blur_four_samples(p, n, blur_ping_buffer, 0x40, 0x40, 1, 6, 6, blur_pong_buffer, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0,
                  0, 0, 0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    vif_blur_four_samples(p, n, blur_pong_buffer, 0x40, 0x40, 1, 6, 6, blur_small_buffer, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0,
                  0, 0, 0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
}

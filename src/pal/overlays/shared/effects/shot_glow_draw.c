/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 quad_corners;
extern s32 quad_uvs;
extern u8 strip_texcoord_sets[];
extern void gs_set_texture_pal(s32 *, s32);
extern void gs_set_blend_mode(s32 *, s32, s32, s32);
extern void draw_buffers_submit(s32 *, s32, s32, s32);
extern void copy_aligned(s32, void *, s32);
extern s32 weapon_get_level_pal(void *, s32);
extern u32 color_cycle_get(s32);
extern u32 color_mix_pal(u32, u32, f32);
extern void shot_glow_build_ribbon(u128, u32, f32, f32);

static inline u32 address(u32 base, u32 offset) {
    return base + offset;
}

void shot_glow_draw(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 frames = *(s16 *)(vars + 0x20);
    f32 ft = frames;
    s32 frames_left = 25 - frames;
    f32 fade = 1.0f - ft / 25.0f;
    f32 scale;
    f32 s;
    s32 color;

    gs_set_texture_pal(&quad_corners, 0x16);
    copy_aligned(quad_uvs, (void *)address((u32)strip_texcoord_sets, 0x60), 0x20);
    color = 0xBF000F5F;
    if (weapon_get_level_pal(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 9) {
        color = 0xBF5F0F00;
    }
    if (weapon_get_level_pal(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 0x62) {
        color = color_cycle_get(0xBF);
    }
    if (moby[0x20] == 3) {
        s = 1.0f - frames_left * 0.125f;
        scale = s >= 0.0f ? s * 10.0f : 0.0f;
    } else if (moby[0x20] == 4) {
        color = color_mix_pal(color, color & 0xFFFFFF, fade);
    }
    shot_glow_build_ribbon(*(u128 *)(moby + 0x10), color, 1.0f, scale);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    draw_buffers_submit(&quad_corners, 6, 1, 1);
    color = 0xFF00FFFF;
    if (weapon_get_level_pal(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 9) {
        color = -0x100;
    }
    if (weapon_get_level_pal(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 0x62) {
        color = color_cycle_get(0x7F);
    }
    if (moby[0x20] == 3) {
        s = 1.0f - frames_left * 0.25f;
        scale = s >= 0.0f ? s * 10.0f : 0.0f;
    } else if (moby[0x20] == 4) {
        color = color_mix_pal(color, color & 0xFFFFFF, fade);
    }
    shot_glow_build_ribbon(*(u128 *)(moby + 0x10), color, 0.3f, scale);
    gs_set_texture_pal(&quad_corners, 0x16);
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
    draw_buffers_submit(&quad_corners, 6, 1, 1);
}

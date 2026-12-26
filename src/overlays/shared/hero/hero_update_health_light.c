/* PAL donor: src/pal/overlays/shared/hero/hero_update_health_light.c at 9c1d60b1bccd589bccd1d48785417263bd5c5f61. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern s32 hero_is_health_low(void);
extern f32 math_sin(f32);
extern s32 timer_tick_short(s16 *);
extern s16 rand_int(s32, s32);

/* Writes a pulsing color to +0x60 of the hero's moby at +0x23E4, on a 110-frame cycle; it is
   redder while health is low and is altered while the countdown at +0x3D2 runs. Also runs a
   random-interval animation counter at +0x177E. */
void hero_update_health_light(u8 *hero) {
    u8 *moby;
    s32 red;
    s32 blue;
    s32 c2;
    s32 a;
    s32 b;
    s32 flash_timer;
    s32 x;
    s32 y;
    s32 alpha = 0x80;
    s32 u;
    s32 w;
    s32 k;
    s32 l;
    f32 pulse;
    f32 flash_blend;
    s32 period;
    s32 start = 0x14;
    s32 end = 0x2D;
    s32 fade = 5;

    if (*(s16 *)(hero + 0x2E2C) != 0) {
        return;
    }
    moby = *(u8 **)(hero + 0x23E4);
    if (moby == NULL) {
        return;
    }
    c2 = 0x88;
    red = 0x38;
    *(u16 *)(moby + 0x34) |= 0x10;
    if (hero_is_health_low()) {
        red = c2;
    }
    period = 110;
    pulse = math_sin((f32)(game_frame_count % period) / (f32)period * 2.0f * 3.1415927f + -3.1415927f);
    a = (s32)(pulse * 24.0f);
    b = (s32)(pulse * 48.0f);
    x = a + 12;
    blue = a + 0x4C;
    y = b + 0x18;
    c2 = b + 0xA0;
    red += x;
    flash_timer = *(s16 *)(hero + 0x3D2);
    if (flash_timer != 0) {
        flash_blend = 1.0f;
        if (flash_timer > end - fade) {
            flash_blend = (f32)(end - flash_timer) / (f32)fade;
        }
        if (flash_timer < start) {
            flash_blend = (f32)flash_timer / (f32)start;
        }
        u = (s32)(x * flash_blend);
        w = (s32)(y * flash_blend);
        k = (s32)(flash_blend * 112.0f);
        l = (s32)(flash_blend * 72.0f);
        red -= u;
        c2 -= w;
        blue -= u;
        red += k;
        c2 -= l;
    }
    *(u32 *)(moby + 0x60) = (alpha << 24) | (blue << 16) | (c2 << 8) | red;
    if (*(s32 *)(hero + 0x25CC) == 0x7E) {
        return;
    }
    if (timer_tick_short((s16 *)(hero + 0x177C))) {
        c2 = moby[0x54];
        if (c2 == 1) {
            *(s16 *)(hero + 0x177C) = rand_int(0x32, 0xC8);
            *(s16 *)(hero + 0x177E) = c2;
        }
    }
    if (*(s16 *)(hero + 0x177E) != 0) {
        *(s16 *)(hero + 0x177E) += 1;
        if (*(s16 *)(hero + 0x177E) >= 0x16) {
            *(s16 *)(hero + 0x177E) = 0;
        }
    }
}

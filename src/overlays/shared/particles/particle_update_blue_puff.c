/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "ee_color.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 timer_tick_short(u8 *);
extern s32 particle_free(u8 *);

/* Lowers the particle's vertical speed, moves it, grows it, tints it pale blue with alpha from
   its life, turns it and frees it when the timer ends. */
s32 particle_update_blue_puff(u8 *particle) {
    s32 value0;
    u8 *base;
    u8 *vars;
    f32 size_scale;
    f32 growth;
    s16 life;
    s32 value6;
    s32 value7;

    base = (particle);
    vars = (base + 0x20);
    *(vu0_q *)(base + 0x20) = vu0_sub_z(*(vu0_q *)(base + 0x20), vu0_scalar(0x3B449BA6));
    size_scale = *(f32 *)(vars + 0x14);
    growth = (*(f32 *)(vars + 0x10) + 0.00100000005f);
    *(f32 *)(vars + 0x10) = growth;
    life = *(s16 *)(base + 0xA);
    *(vu0_q *)(base + 0x10) = vu0_add_xyz(*(vu0_q *)(base + 0x10), *(vu0_q *)(base + 0x20));
    *(f32 *)(base + 0xC) = ((size_scale * growth) * 210000.0f);
    *(s32 *)(base + 0x4) = (ee_alpha(life) | ee_rgb(0xD2, 0xD2, 0xFF));
    *(u8 *)(base + 0x8) = (*(u8 *)(base + 0x8) + *(u8 *)(vars + 0x18));
    particle += 10;
    value6 = timer_tick_short(particle);
    value0 = value6;
    if (value6 != 0) {
        value7 = particle_free(base);
        value0 = value7;
    }
    return value0;
}

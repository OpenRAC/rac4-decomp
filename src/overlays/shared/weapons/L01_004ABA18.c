/* cflags: -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 D_00223CC4[];
s32 D_L01_00221D78 = 0x2C;
u32 D_L01_00221D7C = 0x5F2020FF;
u32 D_L01_00221D80 = 0x5F2080FF;

extern void draw_beam_between_points(vu0_q, vu0_q, s32, s32, u32, u32, u32, u32, f32, f32, f32);
extern f32 angle_add(f32 angle, f32 step);
extern f32 angle_sub(f32 angle, f32 step);
extern f32 rand_angle(void);
extern void draw_billboard(const f32 *position, s32 texture, u32 color, s32 style,
                          f32 size, f32 depth, f32 rotation);

/* One sprite at the beam's end, turned at random. */
#define SPRITE(texture, color, width)                                                        \
    {                                                                                        \
        f32 size = width;                                                                    \
        func_00452E98(position, texture, color, 1, size, depth, func_00472690());            \
    }

/* A sprite whose size is a multiple of the beam's width. */
#define GLOW(texture, color, multiple)                                                       \
    {                                                                                        \
        f32 ratio = multiple;                                                                \
        SPRITE(texture, color, *(f32 *)(data + 0x1C) * ratio);                               \
    }

/* Draws a beam: two layered beam strips and three glow sprites at its end. */
void func_L01_004ABA18(u8 *object) {
    u8 *data = *(u8 **)(object + 0xAC);
    f32 *position;
    f32 depth;

    if (!data) return;
    *(f32 *)(object + 0x48) += 0.04f;
    if (*(f32 *)(object + 0x48) >= 4.0f) *(f32 *)(object + 0x48) -= 4.0f;
    if (D_00223CC4[0]) return;
    depth = 0.08f;
    position = (f32 *)(data + 0x10);
    draw_beam_between_points(*(vu0_q *)(data + 0x20), *(vu0_q *)(data + 0x10), D_L01_00221D78, 1,
                      D_L01_00221D7C, D_L01_00221D7C, D_L01_00221D7C, D_L01_00221D7C,
                      vec_w(*(vu0_q *)(data + 0x10)), 1.0f, *(f32 *)(object + 0x48));
    draw_beam_between_points(*(vu0_q *)(data + 0x20), *(vu0_q *)(data + 0x10), D_L01_00221D78, 1,
                      D_L01_00221D80, D_L01_00221D80, D_L01_00221D80, D_L01_00221D80,
                      vec_w(*(vu0_q *)(data + 0x10)) * 0.5f, 1.0f, -*(f32 *)(object + 0x48));
    *(f32 *)(object + 0xF0) = angle_add(*(f32 *)(object + 0xF0), 0.10471976f);
    *(f32 *)(object + 0xF4) = angle_sub(*(f32 *)(object + 0xF4), 0.10471976f);
    GLOW(0x39, 0xFF30FF20, 1.5f);
    GLOW(0x39, 0x4F30FF20, 2.0f);
    {
        /* FAKEMATCH: a pin; the load of the width has one dependent more (the next call) and comes first in sched1: in $f0 the ratio has that call too. */
        register f32 ratio __asm__("$f0");

        ratio = 2.5f;
        SPRITE(0x31, 0x6060FF40, *(f32 *)(data + 0x1C) * ratio);
    }
    /* FAKEMATCH: nothing reads object or data again and no code is left; the mentions make object live over all the calls, so global-alloc serves data first ($s1). */
    if (object != data) {
        object = 0;
        data = 0;
    }
    if (data != 0) {
        object = 0;
        data = 0;
    }
}

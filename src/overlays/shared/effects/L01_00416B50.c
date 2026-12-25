/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    union {
        u32 word;
        s8 part[4];
    } color;
    u8 pad04[0xC];
    f32 f10;
    u8 pad14[0x18];
} Ring;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} Moby;

extern s32 draw_camera[2];
extern Ring D_003A5328[4];
extern void copy_aligned(void *, const void *, u32);
extern f32 func_00453BA0(f32);
extern s32 color_mix(s32, s32, f32);
extern void draw_glow_tube(void *, vu0_q *, Ring *, s32, f32, f32, s32, s32, s32, s32);

/* A quotient. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* The squared distance between two points, in x. */
static __inline__ vu0_q squares(const vu0_q *a, const vu0_q *b, vu0_q ones) {
    vu0_q offset = vu0_sub_xyz(*a, *b);

    return vu0_reduce_xyz(vu0_mul(offset, offset), ones);
}

/* Scales the first axis by w and the other two by h. */
static __inline__ void scale_axes(vu0_q *out, const vu0_q *axes, f32 w, f32 h) {
    out[0] = vu0_scale_xyz(axes[0], vu0_float_x(w));
    out[1] = vu0_scale_xyz(axes[1], vu0_float_x(h));
    out[2] = vu0_scale_xyz(axes[2], vu0_float_x(h));
}

/* Draws four bands of light round a point, turned as the object is; they fade and shrink with time. */
void func_L01_00416B50(Moby *moby, vu0_q center, s32 kind, s32 mode, s32 color, s32 color_end, s32 sides, f32 width, f32 height, f32 time, f32 angle, f32 width_end, f32 height_end) {
    Ring rings[4];
    vu0_q saved[2];
    vu0_q matrix[4];
    f32 rest = 1.0f - time;
    f32 wave, w, h, reach;
    s32 i;

    copy_aligned(rings, D_003A5328, sizeof(rings));
    wave = func_00453BA0(angle * rest);
    for (i = 0; i < 4; i++) {
        s32 alpha = (u8)(s32)(time * D_003A5328[i].color.part[3]);

        rings[i].color.word = (alpha << 24) | (color_mix(color, color_end, rest) & 0xFFFFFF);
        rings[i].f10 = ratio(wave, 6.2831855f);
    }
    reach = vu0_read_x(vu0_sqrt(squares(&moby->position, &center, vu0_ones()), saved));
    h = (height_end * height - height) * rest + height;
    w = (width_end * width - width) * rest + width;
    w = w > reach ? reach : w;
    scale_axes(matrix, moby->basis, w, h);
    matrix[3] = center;
    draw_glow_tube(draw_camera, matrix, rings, 4, 0.0f, 0.0f, kind, mode, sides, 1);
}

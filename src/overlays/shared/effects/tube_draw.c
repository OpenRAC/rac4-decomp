/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    f32 x, y;
} Vec2;

extern vu0_q *quad_draw_context_full;
extern s32 *D_00222254;
extern Vec2 *D_00222258;
extern f32 tube_draw_ring_cosines[];
extern f32 tube_draw_ring_sines[];
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern u32 color_mix(u32, u32, f32);
extern void tube_draw_load_transform(const vu0_q *, f32, f32);
extern void tube_draw_emit_rows(s32, u32, vu0_q *, s32 *, Vec2 *, f32, f32, f32);

/* The cosine and sine of an angle. */
static __inline__ void direction(f32 angle, f32 *x, f32 *y) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *x = pair[0];
    *y = pair[1];
}

/* Draws a tube around the z axis of a matrix: up to ten rings whose colour fades out ring by ring, the texture scrolled
 * by phase. */
void tube_draw(s32 *context, vu0_q *m, s32 texture, s32 color, f32 phase, s32 rings, s32 mode) {
    s32 faded;
    s32 count;
    s32 i;
    f32 fade;
    f32 mix;
    f32 angle;
    f32 step;

    gs_set_texture(&quad_draw_context_full, texture);
    step = 0.31415927f;
    gs_set_blend_mode(&quad_draw_context_full, mode, 1, 1);
    switch (mode) {
        case 0:
        case 1:
        case 5:
        case 9:
            faded = color & ~0xFFFFFF;
            break;
        default:
            faded = color & 0xFFFFFF;
            break;
    }
    phase = phase - (f32)(s32)phase + 7.0f;
    {
        vu0_q saved[1];
        vu0_q tip;

        saved[0] = vu0_turn4(vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0x3F800000)), m);
        tip = vu0_to_quad(saved[0]);
        if (rings > 10) {
            count = 10;
        } else {
            count = rings;
        }
        for (i = 0; i < 22; i++) {
            D_00222258[i].x = (f32)((i / 2) & 1);
            if ((i + count) & 1) {
                quad_draw_context_full[i] = tip;
                D_00222254[i] = color;
                D_00222258[i].y = phase;
            }
        }
    }
    if (rings < 0) {
        fade = 0.0f;
    } else {
        fade = 1.0f / (f32)rings;
    }
    mix = 0.0f;
    angle = 0.0f;
    tube_draw_load_transform(m, tube_draw_ring_cosines[1], tube_draw_ring_sines[1]);
    while (count != 0) {
        f32 x;
        f32 y;
        s32 side;
        u32 tint;

        angle += step;
        mix += fade;
        direction(angle, &x, &y);
        phase -= 1.0f;
        tint = color_mix(color, faded, mix);
        side = count & 1;
        tube_draw_emit_rows(11, tint, quad_draw_context_full + side, D_00222254 + side, D_00222258 + side, x,
                          phase, y);
        count--;
        draw_buffers_submit(&quad_draw_context_full, 22, 1, 1);
    }
}

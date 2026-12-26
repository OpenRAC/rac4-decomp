/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 u, v;
} Spot;

/* The texture coordinates of the strip that is being drawn. */
typedef struct {
    Spot *spots;
} Spots;

extern vu0_q *D_00221270;
extern Spots ribbon_strip_uvs;
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void ring_strip_fill_points(s32, f32, f32, const vu0_q *, s32, f32 *, s32);
extern f32 math_sin(f32);

/* Draws a round shape as a run of textured strips between rings of points: the size of the rings follows a sine from one end to the
 * other, and the two columns of the texture alternate between them. */
void draw_ring_strip_shell(u8 *unused, s32 count, const vu0_q *matrix, s32 texture, s32 pad, f32 width, f32 low, f32 high, f32 height, s32 color, s32 mode) {
    s32 i, k;
    s32 any = count > 0;
    s32 n;
    f32 radius;
    f32 x;
    f32 step;
    f32 half;
    f32 dx;

    n = 1;
    if (any) {
        n = count;
    }
    gs_set_texture(&D_00221270, texture);
    gs_set_blend_mode(&D_00221270, mode, 1, 1);
    for (k = 0; k < 22; k++) {
        ribbon_strip_uvs.spots[k].u = (k / 2) & 1;
    }
    radius = n >= 2 ? low : high;
    x = width;
    step = (high - low) * 2.0f / (f32)(n & ~1);
    dx = width * 2.0f / (f32)n;
    half = (f32)n * 0.5f;
    ring_strip_fill_points(0, radius, x, matrix, 22, &height, color);
    for (i = 1; i <= n; i++) {
        f32 t = fabs_asm(half - (f32)i);

        if (t <= 0.5f) {
            radius = high;
            if (n & 1) {
                x -= dx;
            } else {
                x = 0.0f;
            }
        } else {
            t = half - t;
            if (t == 0.0f) {
                radius = low;
            } else {
                f32 angle = (step * t + low) * 1.5707964f;

                angle = angle / high;
                radius = math_sin(angle) * high;
            }
            x -= dx;
        }
        ring_strip_fill_points(i & 1, radius, x, matrix, 22, &height, color);
        draw_buffers_submit(&D_00221270, 22, 1, 1);
    }
}

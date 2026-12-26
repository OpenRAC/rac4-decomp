/* cflags: @stackargs @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 color;
    f32 position[3];
    f32 u;
    f32 v;
    u8 pad18[0x14];
} Vertex;

extern s32 draw_camera[2];
extern void copy_aligned(void *, const void *, u32);
extern f32 angle_wrap_floor(f32);
extern s32 color_mix(s32, s32, f32);
extern void draw_glow_tube(void *, vu0_q *, Vertex *, s32, f32, f32, s32, s32, s32, s32);

void explosive_shot_draw_blast_strip(void *moby, Vertex *source, s32 count, vu0_q *frame, f32 length, f32 width, f32 glow, f32 fade, f32 spin,
                       s32 texture, s32 flags, s32 color, s32 dark, f32 length_grown, f32 width_grown, s32 mode) STACK_ARGS;

/* Draws a copy of a strip of vertices whose colour fades from one to the other as it glows less, turned round its axis by
 * the offset of its texture, and grown in length and width on the way. */
void explosive_shot_draw_blast_strip(void *moby, Vertex *source, s32 count, vu0_q *frame, f32 length, f32 width, f32 glow, f32 fade,
                       f32 spin, s32 texture, s32 flags, s32 color, s32 dark, f32 length_grown, f32 width_grown, s32 mode) {
    Vertex vertices[count];
    vu0_q m[4];
    s32 i;
    f32 rest = 1.0f - glow;
    f32 turn;
    f32 x;
    f32 y;

    copy_aligned(vertices, source, count * sizeof(Vertex));
    turn = angle_wrap_floor(spin * rest);
    for (i = 0; i < count; i++) {
        s32 alpha = (u8)(s32)(glow * (source[i].color >> 24));

        vertices[i].color = (alpha << 25) | (color_mix(color, dark, rest) & 0xFFFFFF);
        vertices[i].u = turn / 6.2831855f;
    }
    x = (length_grown * length - length) * rest + length;
    y = (width_grown * width - width) * rest + width;
    m[0] = vu0_scale_xyz(frame[0], vu0_float_x(x));
    m[1] = vu0_scale_xyz(frame[1], vu0_float_x(y));
    m[2] = vu0_scale_xyz(frame[2], vu0_float_x(y));
    m[3] = frame[3];
    draw_glow_tube(draw_camera, m, vertices, count, 0.0f, 0.0f, texture, flags, mode, 1);
}

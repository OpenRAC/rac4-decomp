/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x12];
    s16 f32_;
    u8 pad34[0x78];
    void *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern vu0_q *quad_corners;
extern u32 *quad_colors;
extern TexCoord *quad_uvs;
extern s32 draw_camera[2];
extern vu0_q camera_position[];
extern s32 game_frame_count;
typedef struct {
    u8 pad00[0x2EC];
    Moby *moby;
} Player;

extern Player *hero_pointers[];
extern f32 ring_cosine_table[];
extern f32 ring_sine_table[];

s32 ring_pad_ring_period_frames = 0x64;
f32 ring_pad_height = 1.0f;
f32 ring_pad_alpha = 128.0f;

extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Draws three rings that rise from a moby and fade, each a third of the way behind the last. While the first player
   stands on it they are lower and darker. */
void ring_pad_draw_rings(Moby *moby) {
    f32 range, phase;
    s32 count, step, verts, period, i, j;
    u32 color;

    if (effect_sphere_is_visible(draw_camera, &moby->position, moby->f32_, 1.65f) == -1) {
        return;
    }
    range = distance(moby->position, camera_position[0]);
    if (range > 200.0f) {
        return;
    }
    if (hero_pointers[0]->moby == moby) {
        if (ring_pad_height > 0.5f) {
            ring_pad_height -= 0.05f;
        }
        if (ring_pad_alpha > 64.0f) {
            ring_pad_alpha -= 2.0f;
        }
    } else {
        if (ring_pad_height < 1.0f) {
            ring_pad_height += 0.05f;
        }
        if (ring_pad_alpha < 128.0f) {
            ring_pad_alpha += 2.0f;
        }
    }
    count = 16;
    step = 64 / count;
    color = 0xFFAA70;
    gs_set_texture_pal(&quad_corners, 0x2B);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    period = (ring_pad_ring_period_frames * 5 + 2) / 6;
    phase = (f32)(game_frame_count % period) / period;
    verts = (count + 1) * 2;
    for (i = 0; i < 3; i++) {
        f32 fade = 1.0f - fabs_asm(0.5f - phase) * 2.0f;
        vu0_q *points = quad_corners;
        u32 *colors = quad_colors;
        TexCoord *coords = quad_uvs;
        f32 middle = i * 0.2f;
        u32 color0 = color | ((s32)(ring_pad_alpha * fade) << 24);
        u32 color1 = color | ((s32)(ring_pad_alpha * 0.5f * fade) << 24);

        for (j = 0; j <= count; j++) {
            f32 y = ring_sine_table[j * step];
            f32 x = ring_cosine_table[j * step];
            vu0_q direction = vu0_turn(vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0)), moby->basis);

            points[0] = vu0_add_xyz(moby->position, vu0_scale_xyz(direction, vu0_const_x(0x3F933333)));
            points[0] = vu0_add_z(points[0], vu0_float_x(phase * ring_pad_height + 0.35f));
            points[1] = vu0_add_xyz(moby->position, vu0_scale_xyz(direction, vu0_const_x(0x3FD33333)));
            points[1] = vu0_add_z(points[1], vu0_float_x(phase * ring_pad_height + 0.25f));
            colors[0] = color0;
            colors[1] = color1;
            coords[0].u = y * (0.8f - phase * 0.3f) + middle;
            coords[0].v = x * (0.8f - phase * 0.3f) + middle;
            coords[1].u = y * (1.0f - phase * 0.3f) + middle;
            coords[1].v = x * (1.0f - phase * 0.3f) + middle;
            points += 2;
            colors += 2;
            coords += 2;
        }
        draw_buffers_submit(&quad_corners, verts, 1, 1);
        phase += 1.0f / 3.0f;
        if (phase > 1.0f) {
            phase -= 1.0f;
        }
    }
}

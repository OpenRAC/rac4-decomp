/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u32 color;
    u32 f4;
} TeamColors;

typedef struct {
    u8 pad00[8];
    s32 team;
    u8 pad0C[0x44];
    f32 strength;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x12];
    s16 f32_;
    u8 pad34[0x78];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern vu0_q *quad_corners;
extern u32 *quad_colors;
extern TexCoord *quad_uvs;
extern s32 draw_camera[2];
extern vu0_q camera_position[];
extern s32 game_frame_count;
extern s32 multiplayer_match_mode;
extern TeamColors team_colors[];
extern f32 ring_cosine_table[];
extern f32 ring_sine_table[];

extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Draws three rings that rise from a moby and fade, in its own colour, each a third of the way behind the last. */
void vehicle_pad_draw_rings(Moby *moby) {
    Vars *vars;
    f32 range, alpha, phase;
    s32 segments, step, i, j, verts;
    u32 color;

    if (effect_sphere_is_visible(draw_camera, &moby->position, moby->f32_, 4.0f) == -1) {
        return;
    }
    vars = moby->vars;
    range = distance(moby->position, camera_position[0]);
    if (range > 40.0f) {
        return;
    }
    segments = 16;
    if (range > 24.0f) {
        segments = 8;
    }
    step = 64 / segments;
    alpha = 1.0f;
    if (range > 32.0f) {
        alpha = 1.0f - (range - 32.0f) * 0.125f;
    }
    alpha *= vars->strength * 128.0f;
    if (multiplayer_match_mode == 1) {
        color = team_colors[vars->team].color & 0xFFFFFF;
    } else {
        color = team_colors[0].color & 0xFFFFFF;
    }
    gs_set_texture(&quad_corners, 0x20);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    phase = (f32)(game_frame_count % 40) / 40.0f;
    verts = (segments + 1) * 2;
    for (i = 0; i < 3; i++) {
        f32 fade = 1.0f - fabs_asm(0.5f - phase) * 2.0f;
        vu0_q *points = quad_corners;
        u32 *colors = quad_colors;
        TexCoord *coords = quad_uvs;
        f32 middle = i * 0.2f;
        u32 color0 = color | ((s32)(alpha * fade) << 24);
        u32 color1 = color | ((s32)(alpha * 0.5f * fade) << 24);

        for (j = 0; j <= segments; j++) {
            f32 y = ring_sine_table[j * step];
            f32 x = ring_cosine_table[j * step];
            vu0_q way = vu0_turn(vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0)), moby->basis);

            points[0] = vu0_add_xyz(moby->position, vu0_scale_xyz(way, vu0_const_x(0x40400000)));
            points[0] = vu0_add_z(points[0], vu0_float_x(phase * 1.4f + 0.7f));
            points[1] = vu0_add_xyz(moby->position, vu0_scale_xyz(way, vu0_const_x(0x40800000)));
            points[1] = vu0_add_z(points[1], vu0_float_x(phase * 1.4f + 0.5f));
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

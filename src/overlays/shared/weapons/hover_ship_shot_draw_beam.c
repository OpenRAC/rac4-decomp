/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q way;
    vu0_q end;
    u8 pad20[0x10];
    f32 length;
    f32 range;
    s32 team;
    u8 pad3C[6];
    u8 has_end;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x32 - 0x21];
    s16 draw_dist;
    u8 pad34[0xAC - 0x34];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    s32 color;
    u8 pad4[0xC];
} Team;

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    vu0_q *points;
    s32 *colors;
} Strip;

s32 D_00220C7C = 0xff804030;
f32 D_00220C80 = 1.0f;
f32 D_00220C84 = 0.5f;
f32 D_00220C88 = 0.35f;
s32 hover_ship_beam_core_texture = 0x15;
s32 hover_ship_beam_core_scroll_period = 0x1E;
s32 D_00220C94 = 7;
s32 D_00220C98 = 0;
s32 D_00220C9C = 0x60804030;
f32 D_00220CA0 = 1.2f;
f32 D_00220CA4 = 1.5f;
f32 D_00220CA8 = 1.05f;
s32 hover_ship_beam_glow_texture = 0x16;
s32 hover_ship_beam_glow_scroll_period = 0x1E;
s32 D_00220CB4 = 5;
s32 D_00220CB8 = 0;
f32 hover_ship_beam_glow_start_reach = 0.0f;
f32 hover_ship_beam_quad_half_width = 0.4f;
f32 str_fff_3 = 0.9f;
f32 D_00220CC8 = 0.75f;
s32 hover_ship_beam_quad_texture = 14;
s32 hover_ship_beam_quad_blend_mode = 0;
s32 hover_ship_shot_ribbon_uv_set = 3;
s32 hover_ship_shot_ribbon_color = 0xff804030;

extern s32 game_frame_count;
extern Strip quad_corners;
extern struct {
    TexCoord *value;
} quad_uvs;
extern s32 draw_camera;
extern vu0_q camera_eye_position[];
extern TexCoord quad_uv_table[][4];
extern Team team_colors[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern s32 color_mix(s32, s32, f32);
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);
extern s32 camera_test_segment_in_view(void *, vu0_q, vu0_q, f32, f32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* A vector with a new length. */
static __inline__ vu0_q with_length(vu0_q v, f32 length) {
    return vu0_resize_copy(v, length);
}

/* The cross product of two vectors. */
static __inline__ void cross_into(vu0_q *out, vu0_q a, vu0_q b) {
    s32 acc;

    *out = vu0_cross_acc(b, a, b, acc);
}

/* Draws a beam: up to two layers of it from its end back, the second one fading in with its length, and a ribbon with a
   point along its middle that faces the camera. */
void hover_ship_shot_draw_beam(Moby *moby) {
    vu0_q way;
    vu0_q view, side, tip;
    Vars *vars = moby->vars;
    f32 length, reach;
    s32 first, second, middle;

    if (moby == 0) {
        return;
    }
    if (moby->state == 0xFE) {
        return;
    }
    if (moby->state == 0xFD) {
        return;
    }
    if (vars == 0) {
        return;
    }
    if (vars->has_end) {
        way = vars->end;
        way = vu0_sub_xyz(way, moby->position);
        length = length_of(way);
        reach = length / vars->range;
    } else {
        way = vu0_resize_copy(vars->way, vars->length);
        length = vars->length;
        reach = length / vars->range;
    }
    if (camera_test_segment_in_view(&draw_camera, vu0_add_xyz(moby->position, way), moby->position, moby->draw_dist, 1.0f) == -1) {
        return;
    }
    if (vars->team == -1) {
        first = D_00220C7C;
        second = D_00220C9C;
        middle = hover_ship_shot_ribbon_color;
    } else {
        first = color_mix(team_colors[vars->team].color | 0xFF000000, 0xFF808080, 0.2f);
        second = color_mix(team_colors[vars->team].color | 0x30000000, 0x30808080, 0.5f);
        middle = color_mix(team_colors[vars->team].color | 0xFF000000, 0xFF808080, 0.3f);
    }
    {
        vu0_q rows[4];
        const vu0_q *basis = moby->basis;

        if (reach > hover_ship_beam_glow_start_reach) {
            f32 phase = (f32)(game_frame_count % hover_ship_beam_core_scroll_period) / (f32)hover_ship_beam_core_scroll_period;

            rows[2] = vu0_scale_xyz(basis[0], vu0_load_x(D_00220C80));
            rows[0] = vu0_scale_xyz(basis[1], vu0_load_x(D_00220C84));
            rows[1] = vu0_scale_xyz(basis[2], vu0_load_x(D_00220C88));
            rows[3] = vu0_sub_xyz(vu0_add_xyz(moby->position, way), rows[2]);
            tube_draw(&draw_camera, rows, hover_ship_beam_core_texture, first, D_00220C94, D_00220C98, phase);
        }
        {
            f32 phase = (f32)(game_frame_count % hover_ship_beam_glow_scroll_period) / (f32)hover_ship_beam_glow_scroll_period;
            f32 fade = (reach - hover_ship_beam_glow_start_reach) / (1.0f - hover_ship_beam_glow_start_reach);

            rows[2] = vu0_scale_xyz(vu0_scale_xyz(basis[0], vu0_load_x(D_00220CA0)), vu0_float_x(reach));
            rows[0] = vu0_scale_xyz(basis[1], vu0_load_x(D_00220CA4));
            rows[1] = vu0_scale_xyz(basis[2], vu0_load_x(D_00220CA8));
            rows[3] = vu0_sub_xyz(vu0_add_xyz(moby->position, way), rows[2]);
            tube_draw(&draw_camera, rows, hover_ship_beam_glow_texture, color_mix(0, second, fade), D_00220CB4, D_00220CB8, phase);
        }
    }
    view = vu0_sub_xyz(moby->position, camera_eye_position[0]);
    cross_into(&side, way, view);
    side = with_length(side, hover_ship_beam_quad_half_width);
    quad_corners.points[0] = vu0_add_xyz(moby->position, vu0_scale_xyz(side, vu0_load_x(D_00220CC8)));
    quad_corners.points[1] = vu0_sub_xyz(moby->position, vu0_scale_xyz(side, vu0_load_x(D_00220CC8)));
    tip = vu0_add_xyz(moby->position, vu0_scale_xyz(way, vu0_load_x(str_fff_3)));
    quad_corners.points[2] = vu0_add_xyz(tip, side);
    quad_corners.points[3] = vu0_sub_xyz(tip, side);
    quad_corners.points[4] = vu0_add_xyz(quad_corners.points[0], way);
    quad_corners.points[5] = vu0_add_xyz(quad_corners.points[1], way);
    gs_set_texture(&quad_corners, hover_ship_beam_quad_texture);
    gs_set_blend_mode(&quad_corners, hover_ship_beam_quad_blend_mode, 1, 1);
    copy_aligned(quad_uvs.value, quad_uv_table[hover_ship_shot_ribbon_uv_set], 0x20);
    quad_uvs.value[4] = quad_uvs.value[0];
    quad_uvs.value[5] = quad_uvs.value[1];
    quad_corners.colors[0] = middle & 0xFFFFFF;
    quad_corners.colors[1] = quad_corners.colors[0];
    quad_corners.colors[2] = middle;
    quad_corners.colors[3] = quad_corners.colors[2];
    quad_corners.colors[4] = quad_corners.colors[0];
    quad_corners.colors[5] = quad_corners.colors[1];
    draw_buffers_submit(&quad_corners, 6, 1, 1);
}

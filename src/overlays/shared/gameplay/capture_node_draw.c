/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 color;
    u8 pad04[4];
    f32 f08;
    u8 pad0C[0x20];
} Ring;

typedef struct {
    s32 glow_alpha;
    u8 pad04[8];
    f32 capture_fraction;
    s16 color_index;
    s16 team;
    s16 f14;
    u8 pad16[6];
    f32 flash;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 u;
    f32 v;
} Spot;

extern s32 game_frame_count;
extern s32 multiplayer_match_mode;
extern struct {
    vu0_q *value;
} quad_corners;
extern struct {
    s32 *value;
} quad_colors;
extern struct {
    Spot *value;
} quad_uvs;
extern s32 draw_camera[2];
extern vu0_q camera_position;
extern Ring D_003AB440[2];
extern Ring capture_node_fraction_rings[5];
extern s32 shot_colors[][4];

extern vu0_q D_003AB380[12];

s32 capture_node_flat_texture = 0x16;
f32 capture_node_low_detail_distance = 16.0f;
f32 capture_node_flat_distance = 32.0f;
s32 capture_node_near_sides = 16;
s32 capture_node_far_sides = 8;
f32 capture_node_flat_second_alpha_scale = 0.6f;
f32 capture_node_flat_first_alpha_scale = 1.75f;
vu0_q *capture_node_flat_corners_ptr = D_003AB380;

extern void libc_memset(void *, s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern s32 color_mix(s32, s32, f32);
extern s32 lerp_int(s32, s32, f32);
extern f32 lerp_float(f32, f32, f32);
extern void draw_glow_tube(void *, vu0_q *, Ring *, s32, s32, f32, f32, s32, s32, s32);

/* The three color bytes doubled, each at most 0xFF. */
static __inline__ s32 doubled(s32 color) {
    s32 rgb = color & 0xFFFFFF;
    s32 rest = color & 0xFF000000;
    s32 high = rgb & 0x808080;

    rgb = (rgb << 1) | ((0x808080 - (high >> 7)) ^ 0x808080);
    return rest | rgb;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The cross product of two vectors, scaled to length 1. */
static __inline__ void unit_cross(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q first = *a;
    vu0_q r = vu0_cross_xyz(*b, first, *b);

    vu0_normalize(&r);
    set_vec(out, &r);
}

/* Draws the rings of a light, far away as flat sprites and near as round bands. */
void capture_node_draw(Moby *moby) {
    vu0_q matrix[4];
    Vars *vars = moby->vars;
    Ring *rings;
    s32 sides;
    s32 mode;
    s32 i;
    s32 color;
    s32 column = 2;

    {
        vu0_q saved[1];

        matrix[0] = saved[0] = vu0_rotated_axis();
    }
    matrix[1] = moby->basis[0];
    matrix[2] = moby->basis[1];
    matrix[3] = moby->position;
    if (multiplayer_match_mode == 1 && vars->team != 10 && vars->capture_fraction > 0.005f && vars->capture_fraction < 0.995f) {
        s32 alpha;
        s32 kind;
        f32 slow;
        f32 fast;

        capture_node_fraction_rings[1].f08 = lerp_float(3.5f, 2.25f, vars->capture_fraction);
        capture_node_fraction_rings[2].f08 = lerp_float(7.5f, 1.5f, vars->capture_fraction);
        capture_node_fraction_rings[3].f08 = lerp_float(10.0f, 1.455f, vars->capture_fraction);
        capture_node_fraction_rings[4].f08 = lerp_float(16.0f, 1.41f, vars->capture_fraction);
        if (vars->capture_fraction > 1.0f) {
            alpha = 0xFF;
        } else {
            alpha = lerp_int(0, 0xFF, vars->capture_fraction);
        }
        alpha = alpha << 24;
        switch (vars->team) {
        case 1:
            color = 0x80;
            kind = 0x5E;
            break;
        case 0:
            color = 0x800000;
            kind = 0x5F;
            break;
        default:
            color = 0x700070;
            kind = 0x5D;
            break;
        }
        capture_node_fraction_rings[0].color = color;
        capture_node_fraction_rings[4].color = color;
        capture_node_fraction_rings[3].color = capture_node_fraction_rings[2].color = capture_node_fraction_rings[1].color = color | alpha;
        fast = (game_frame_count % 30) / 30.0f;
        slow = (game_frame_count % 60) / 60.0f;
        draw_glow_tube(draw_camera, matrix, capture_node_fraction_rings, 5, kind, fast, slow, 0, 8, 1);
    }
    {
        vu0_q offset = vu0_sub_xyz(camera_position, moby->position);
        vu0_q saved[1];
        f32 distance = vu0_read_x(saved[0] = vu0_sum_xy(vu0_mul(offset, offset)));

        if (distance > capture_node_flat_distance * capture_node_flat_distance) {
            sides = 0;
        } else if (distance > capture_node_low_detail_distance * capture_node_low_detail_distance) {
            sides = capture_node_far_sides;
        } else {
            sides = capture_node_near_sides;
        }
    }
    rings = D_003AB440;
    if (multiplayer_match_mode == 1) {
        color = shot_colors[vars->color_index][column];
        if (vars->f14 != 0) {
            color = color_mix(color, 0x505050, 0.75f);
        }
    } else if (vars->capture_fraction >= 1.0f) {
        color = 0x204080;
    } else {
        color = color_mix(0x10204080, 0x204080, vars->capture_fraction);
    }
    rings[0].color = color + vars->glow_alpha;
    if (multiplayer_match_mode == 1) {
        color = shot_colors[vars->color_index][column + 1];
        if (vars->f14 != 0) {
            color = color_mix(color, 0x505050, 0.75f);
        }
    } else if (vars->capture_fraction >= 1.0f) {
        color = 0x204080;
    } else {
        color = color_mix(0x10204080, 0x204080, vars->capture_fraction);
    }
    rings[1].color = color + vars->glow_alpha;
    if (vars->flash > 0.0f) {
        rings[0].color = color_mix(rings[0].color, 0xFF000000, vars->flash);
        rings[1].color = color_mix(rings[1].color, 0xFFFFFFFF, vars->flash);
        mode = 1;
    } else if (vars->flash < 0.0f) {
        rings[0].color = color_mix(rings[0].color, 0xA0000000, -vars->flash);
        rings[1].color = color_mix(rings[1].color, 0xA0202020, -vars->flash);
        mode = 0;
    } else {
        mode = 0;
    }
    if (sides != 0) {
        for (i = 0; i < 2; i++) {
            rings[i].color = doubled(rings[i].color);
        }
        draw_glow_tube(draw_camera, matrix, rings, 2, 0x16, 0.0f, 0.0f, mode, sides, 0);
    } else {
        vu0_q toward;
        s32 alpha = (s32)(((rings[0].color >> 24) & 0xFF) * capture_node_flat_first_alpha_scale);
        s32 other = (s32)((rings[1].color >> 24) * capture_node_flat_second_alpha_scale);

        alpha = alpha < 0x100 ? alpha : 0xFF;
        rings[1].color = (rings[1].color & 0xFFFFFF) | (other << 24);
        rings[0].color = (rings[0].color & 0xFFFFFF) | (alpha << 24);
        toward = unit_of(vu0_sub_xyz(moby->position, camera_position));
        {
            vu0_q *side = &matrix[1];

            unit_cross(side, &moby->basis[2], &toward);
        }
        {
            vu0_q *up = &matrix[2];

            unit_cross(up, &matrix[0], &matrix[1]);
        }
        gs_set_texture(&quad_corners, capture_node_flat_texture);
        gs_set_blend_mode(&quad_corners, mode, 1, 1);
        {
            Spot spot;
            vu0_q saved[1];

            libc_memset(&spot, 0, sizeof(spot));
            for (i = 0; i < 12; i++) {
                quad_uvs.value[i] = spot;
                quad_colors.value[i] = rings[i & 1].color;
                quad_corners.value[i] = saved[0] = __extension__({ vu0_turn4(capture_node_flat_corners_ptr[i], matrix); });
            }
        }
        quad_colors.value[0] = (quad_colors.value[0] & 0xFFFFFF) | ((quad_colors.value[0] >> 3) & 0x1F000000);
        quad_colors.value[1] = (quad_colors.value[1] & 0xFFFFFF) | ((quad_colors.value[1] >> 3) & 0x1F000000);
        quad_colors.value[10] = quad_colors.value[0];
        quad_colors.value[11] = quad_colors.value[1];
        quad_colors.value[2] = (quad_colors.value[2] & 0xFFFFFF) | ((s32)(((quad_colors.value[2] >> 24) & 0xFF) * 0.75f) << 24);
        quad_colors.value[3] = (quad_colors.value[3] & 0xFFFFFF) | ((s32)(((quad_colors.value[3] >> 24) & 0xFF) * 0.75f) << 24);
        quad_colors.value[8] = quad_colors.value[2];
        quad_colors.value[9] = quad_colors.value[3];
        draw_buffers_submit(&quad_corners, 12, 1, 1);
    }
}

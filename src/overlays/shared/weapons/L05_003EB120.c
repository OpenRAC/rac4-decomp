/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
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
s32 D_00220C8C = 0x15;
s32 D_00220C90 = 0x1E;
s32 D_00220C94 = 7;
s32 D_00220C98 = 0;
s32 D_00220C9C = 0x60804030;
f32 D_00220CA0 = 1.2f;
f32 D_00220CA4 = 1.5f;
f32 D_00220CA8 = 1.05f;
s32 D_00220CAC = 0x16;
s32 D_00220CB0 = 0x1E;
s32 D_00220CB4 = 5;
s32 D_00220CB8 = 0;
f32 D_00220CBC = 0.0f;
f32 D_00220CC0 = 0.4f;
f32 D_00220CC4 = 0.9f;
f32 D_00220CC8 = 0.75f;
s32 D_00220CCC = 14;
s32 D_00220CD0 = 0;
s32 D_00220CD4 = 3;
s32 D_00220CD8 = 0xff804030;

extern s32 game_frame_count;
extern Strip D_00222910;
extern struct {
    TexCoord *value;
} D_00222918;
extern s32 D_00222928;
extern vu0_q D_0022D100[];
extern TexCoord quad_uv_table[][4];
extern Team D_003B7D60[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern s32 color_mix(s32, s32, f32);
extern void func_L00_005B7820(s32 *, vu0_q *, s32, s32, s32, s32, f32);
extern s32 func_L01_0055AAA8(void *, vu0_q, vu0_q, f32, f32);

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
void func_L05_003EB120(Moby *moby) {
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
    if (func_L01_0055AAA8(&D_00222928, vu0_add_xyz(moby->position, way), moby->position, moby->draw_dist, 1.0f) == -1) {
        return;
    }
    if (vars->team == -1) {
        first = D_00220C7C;
        second = D_00220C9C;
        middle = D_00220CD8;
    } else {
        first = color_mix(D_003B7D60[vars->team].color | 0xFF000000, 0xFF808080, 0.2f);
        second = color_mix(D_003B7D60[vars->team].color | 0x30000000, 0x30808080, 0.5f);
        middle = color_mix(D_003B7D60[vars->team].color | 0xFF000000, 0xFF808080, 0.3f);
    }
    {
        vu0_q rows[4];
        const vu0_q *basis = moby->basis;

        if (reach > D_00220CBC) {
            f32 phase = (f32)(game_frame_count % D_00220C90) / (f32)D_00220C90;

            rows[2] = vu0_scale_xyz(basis[0], vu0_load_x(D_00220C80));
            rows[0] = vu0_scale_xyz(basis[1], vu0_load_x(D_00220C84));
            rows[1] = vu0_scale_xyz(basis[2], vu0_load_x(D_00220C88));
            rows[3] = vu0_sub_xyz(vu0_add_xyz(moby->position, way), rows[2]);
            func_L00_005B7820(&D_00222928, rows, D_00220C8C, first, D_00220C94, D_00220C98, phase);
        }
        {
            f32 phase = (f32)(game_frame_count % D_00220CB0) / (f32)D_00220CB0;
            f32 fade = (reach - D_00220CBC) / (1.0f - D_00220CBC);

            rows[2] = vu0_scale_xyz(vu0_scale_xyz(basis[0], vu0_load_x(D_00220CA0)), vu0_float_x(reach));
            rows[0] = vu0_scale_xyz(basis[1], vu0_load_x(D_00220CA4));
            rows[1] = vu0_scale_xyz(basis[2], vu0_load_x(D_00220CA8));
            rows[3] = vu0_sub_xyz(vu0_add_xyz(moby->position, way), rows[2]);
            func_L00_005B7820(&D_00222928, rows, D_00220CAC, color_mix(0, second, fade), D_00220CB4, D_00220CB8, phase);
        }
    }
    view = vu0_sub_xyz(moby->position, D_0022D100[0]);
    cross_into(&side, way, view);
    side = with_length(side, D_00220CC0);
    D_00222910.points[0] = vu0_add_xyz(moby->position, vu0_scale_xyz(side, vu0_load_x(D_00220CC8)));
    D_00222910.points[1] = vu0_sub_xyz(moby->position, vu0_scale_xyz(side, vu0_load_x(D_00220CC8)));
    tip = vu0_add_xyz(moby->position, vu0_scale_xyz(way, vu0_load_x(D_00220CC4)));
    D_00222910.points[2] = vu0_add_xyz(tip, side);
    D_00222910.points[3] = vu0_sub_xyz(tip, side);
    D_00222910.points[4] = vu0_add_xyz(D_00222910.points[0], way);
    D_00222910.points[5] = vu0_add_xyz(D_00222910.points[1], way);
    gs_set_texture(&D_00222910, D_00220CCC);
    gs_set_blend_mode(&D_00222910, D_00220CD0, 1, 1);
    copy_aligned(D_00222918.value, quad_uv_table[D_00220CD4], 0x20);
    D_00222918.value[4] = D_00222918.value[0];
    D_00222918.value[5] = D_00222918.value[1];
    D_00222910.colors[0] = middle & 0xFFFFFF;
    D_00222910.colors[1] = D_00222910.colors[0];
    D_00222910.colors[2] = middle;
    D_00222910.colors[3] = D_00222910.colors[2];
    D_00222910.colors[4] = D_00222910.colors[0];
    D_00222910.colors[5] = D_00222910.colors[1];
    draw_buffers_submit(&D_00222910, 6, 1, 1);
}

/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x4C];
    Moby *(*controlled)(Hero *);
} HeroOps;

struct Hero {
    u8 pad0000[0x14];
    HeroOps *ops;
    u8 pad0018[0x266D - 0x18];
    u8 remote;
};

typedef struct {
    u8 pad00[0x10];
    vu0_q near_end;
    vu0_q far_end;
    u8 pad30[0x41 - 0x30];
    u8 kind;
    u8 pad42[0x5C - 0x42];
    f32 phase;
    f32 strength;
    Hero *hero;
} Vars;

struct Moby {
    u8 pad00[0xAC];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[3];
};

extern Moby *current_view;
extern vu0_q *quad_corners;
extern s32 draw_camera;
extern f32 lerp_float(f32, f32, f32);
extern s32 color_cycle_get(s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern f32 angle_sub(f32, f32);
extern void draw_disc_rim_band(void *, const vu0_q *, s32, s32, f32, f32, s32, f32, s32, s32);

/* Copies three axes. */
static __inline__ void set_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

/* A point some way along a direction. */
static __inline__ vu0_q along(vu0_q from, vu0_q way, f32 distance) {
    return vu0_add_xyz(from, vu0_scale_xyz(way, vu0_float_x(distance)));
}

/* Draws a beam as thirty rings along an object's first axis, wider and brighter with its strength. */
void scoped_rifle_shot_draw_rings(Moby *moby) {
    Vars *vars = moby->vars;
    s32 color = 0x80805040;
    f32 width = lerp_float(0.225f, 0.45f, vars->strength);
    f32 phase = vars->phase;
    vu0_q matrix[4];
    vu0_q swap, wide, ten;
    s32 i;

    if (vars->kind == 2) {
        color = color_cycle_get(0x80);
    }
    color = ((s32)(vars->strength * 255.0f) << 24) | (color & 0xFFFFFF);
    wide = vu0_float_x(width);
    ten = vu0_const_x(0x41200000);
    for (i = 0; i < 30; i++) {
        set_rows(matrix, moby->axes);
        vu0_store_unit(&matrix[3]);
        matrix[0] = vu0_scale_xyz(matrix[0], ten);
        matrix[1] = vu0_scale_xyz(matrix[1], wide);
        matrix[2] = vu0_scale_xyz(matrix[2], wide);
        if (vars->hero && vars->hero->remote && vars->hero->ops->controlled(vars->hero) == current_view) {
            matrix[3] = along(vars->near_end, moby->axes[0], i * 5.0f);
        } else {
            matrix[3] = along(vars->far_end, moby->axes[0], i * 5.0f);
        }
        swap = matrix[0];
        matrix[0] = matrix[2];
        matrix[2] = swap;
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        gs_set_texture(&quad_corners, 0x4F);
        draw_disc_rim_band(&draw_camera, matrix, color, color, 0.0f, vars->phase, 0x10, 1.0f, 0, 1);
        phase = angle_sub(phase, 0.5235988f);
    }
}

/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q position;
    u8 pad10[0x470 - 0x10];
} View;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

typedef struct {
    u8 pad00[0xC];
    s32 team;
    u8 pad10[0x250 - 0x10];
    u8 trail[0x10];
} HomingShotPvars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    HomingShotPvars *vars;
} Moby;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[0x3C - 0x1C];
    s32 f3C;
} TrailStyle;

extern vu0_q *quad_corners;
extern s32 *quad_colors;
extern void *quad_uvs;
extern s32 draw_camera;
extern View camera_eye_position[];
extern Axes camera_view_axes[];
extern s32 current_view;
extern TrailStyle homing_shot_trail_style;
extern vu0_q billboard_corner_offsets[4];
extern u8 quad_uv_table[];
extern s32 hover_ship_team_colors[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern s32 color_mix(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void trail_draw(void *, void *);

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    return vu0_cross_acc(old, a, b, *acc);
}

/* v turned by a unit quaternion. */
static __inline__ vu0_q turn(vu0_q v, vu0_q quat, s32 *acc) {
    return vu0_spin_acc(v, vu0_scale(quat, vu0_root2_x()), *acc);
}

/* The same for a turn right behind a cross product with the same acc. */
static __inline__ vu0_q turn_first(vu0_q v, vu0_q quat, s32 *acc) {
    return vu0_spin_on_acc(v, vu0_scale(quat, vu0_root2_x()), *acc);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* Gives the four corners of the sprite one colour. */
static __inline__ void set_colors(s32 color) {
    quad_colors[0] = color;
    quad_colors[1] = color;
    quad_colors[2] = color;
    quad_colors[3] = color;
}

/* Puts the four corners of a sprite, turned about the line of sight. */
static __inline__ void place_turned(const vu0_q *at, f32 size, f32 angle) {
    vu0_q m[4];
    vu0_q view, side, up, quat, right;
    s32 i, acc;
    f32 depth = size * 0.5f;

    view = vu0_sub_xyz(camera_eye_position[0].position, *at);
    vu0_normalize(&view);
    side = cross(view, camera_view_axes[current_view].rows[0], view, &acc);
    up = cross(side, view, side, &acc);
    quat = vu0_axis_quat(view, angle * 0.5f);
    view = turn_first(view, quat, &acc);
    side = turn(side, quat, &acc);
    up = turn(up, quat, &acc);
    side = vu0_resize_at_acc(&side, size, &acc);
    right = side;
    side = vu0_resize_at_acc(&up, size, &acc);
    up = side;
    side = vu0_resize_at_acc(&view, depth, &acc);
    side = vu0_set_w_one(vu0_add_xyz(side, *at));
    set_rows(m, view, right, up, side);
    for (i = 0; i < 4; i++) {
        vu0_q *to = quad_corners;
        vu0_q out[1];

        out[0] = vu0_turn4_row(billboard_corner_offsets[i], m[0], m[1], m[2], m[3], acc);
        to[i] = out[0];
    }
}

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void homing_shot_draw_glow(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Draws an object's glow as two turned sprites, in the colour of its team. */
void homing_shot_draw_glow(Moby *moby) {
    HomingShotPvars *vars = moby->vars;
    f32 size;
    s32 color;

    if (vars == 0 || moby == 0 || moby->state == 0xFE || moby->state == 0xFD || (moby->mode_flags & 2)) {
        return;
    }
    if (vars->team == -1) {
        homing_shot_trail_style.f10 = 0xF05040;
        homing_shot_trail_style.f3C = 0x40807870;
        homing_shot_trail_style.f18 = 0x585450;
    } else {
        homing_shot_trail_style.f10 = color_mix(hover_ship_team_colors[vars->team], 0x808080, 0.5f);
        homing_shot_trail_style.f3C = color_mix(hover_ship_team_colors[vars->team], 0x808080, 0.8f) | 0x7F000000;
        homing_shot_trail_style.f18 = color_mix(hover_ship_team_colors[vars->team], 0x606060, 0.8f);
    }
    if (moby->state != 3) {
        gs_set_texture(&quad_corners, 0x31);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        copy_aligned(quad_uvs, entry(quad_uv_table, 3), 0x20);
        color = color_mix(hover_ship_team_colors[vars->team], 0x808080, 0.5f) | 0xA0000000;
        set_colors(color);
        size = rand_range(0.15f, 0.175f);
        size = size + size;
        place_turned(&moby->position, size, rand_angle());
        draw_buffers_submit_quad(&quad_corners, 1);
        color = color_mix(hover_ship_team_colors[vars->team], 0x808080, 0.25f) | 0x80000000;
        set_colors(color);
        size *= rand_range(2.0f, 3.0f);
        place_turned(&moby->position, size, rand_angle());
        draw_buffers_submit_quad(&quad_corners, 1);
        homing_shot_trail_style.f10 |= 0x80000000;
    } else {
        homing_shot_trail_style.f10 &= 0xFFFFFF;
    }
    trail_draw(&draw_camera, vars->trail);
}

/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    u8 pad70[0x20];
} Quad;

typedef struct {
    u8 pad00[0x4C];
    s32 (*get_view)(void *);
} Methods;

/* The player who holds the weapon. */
typedef struct {
    u8 pad00[0x14];
    Methods *methods;
} Holder;

/* What the object keeps for itself. */
typedef struct {
    vu0_q direction;
    u8 pad10[0x40 - 0x10];
    Holder *holder;
    u8 pad44[0x70 - 0x44];
    f32 star_step;
    f32 beam_step;
    f32 spin[2];
    s32 glow_frames;
    f32 glow_step;
    s16 star_frames;
    s16 beam_frames;
    f32 star_angle;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 type;
} Moby;

typedef struct Display {
    u8 fields[0x150];
    s16 width;
    s16 height;
} Display;

extern Display display_settings;
extern s32 current_view;
f32 muzzle_star_ray_length = 4.0f;
f32 muzzle_star_base_width = 0.1f;
f32 muzzle_star_tip_width = 0.5f;
f32 muzzle_blade_full_width = 1.5f;
f32 muzzle_blade_faded_width = 20.0f;
f32 muzzle_blade_spin_first = 2.0f;
f32 muzzle_blade_spin_second = -2.5f;
f32 muzzle_glow_size = 0.04f;
f32 muzzle_screen_tint_alpha = 32.0f;
extern u8 quad_corners[4];
extern vu0_q cameras[];

extern void draw_screen_rect(s32, s32, s32, s32, s32);
extern void gfx_draw_textured_quad(void *, Quad *, s32, s32);
extern void gs_set_register_cached(void *, s32, u64, s32);
extern f32 angle_add(f32, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void quad_set_texture_state(Quad *, s32, s32, s32);

/* Turns an angle on by a step. */
static __inline__ void spin(f32 *angle, f32 step) {
    *angle = angle_add(*angle, step);
}

/* A vector of length 1 in the same direction. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Copies a vector. */
static __inline__ void copy_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Writes a vector to a place. */
static __inline__ void copy_to(vu0_q *out, vu0_q v) {
    copy_vec(out, &v);
}

/* Turns a vector by a quaternion. */
static __inline__ void turn_by(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    s32 acc;

    *out = vu0_spin_acc(*v, vu0_scale_root2(*quat), acc);
}

/* Turns a vector about a unit axis. */
static __inline__ vu0_q turned(vu0_q v, vu0_q axis, f32 angle) {
    s32 acc;

    return vu0_spin_acc(v, vu0_scale_root2(vu0_axis_quat(axis, angle * 0.5f)), acc);
}

/* Gives the four corners of a quad one color. */
static __inline__ void set_color(Quad *quad, u32 color) {
    quad->color[3] = color;
    quad->color[2] = color;
    quad->color[1] = color;
    quad->color[0] = color;
}

/* The sum and the difference of two directions or points. */
static __inline__ void add_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* Stores one vector minus another. */
static __inline__ void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* The cross product of two directions. */
static __inline__ vu0_q cross_of(const vu0_q *a, const vu0_q *b) {
    return vu0_cross_xyz(*a, *b, *a);
}

/* The corners of a quad around a point, along two half diagonals of its sides; end is the middle of the side drawn last. */
static __inline__ void set_corners(Quad *quad, const vu0_q *middle, const vu0_q *along, const vu0_q *side, vu0_q *end) {
    add_to(end, middle, along);
    add_to(&quad->v[0], end, side);
    sub_to(&quad->v[1], end, side);
    sub_to(end, middle, along);
    add_to(&quad->v[2], end, side);
    sub_to(&quad->v[3], end, side);
}

/* FAKEMATCH: the disc saves $s3, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its daddu copies
 * show it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void shock_cannon_muzzle_light_draw(Moby *moby) __attribute__((register_precision(s3, 128)));

/* Draws the light at the muzzle of a weapon for the player who holds it: a star of eight rays, two crossing blades that spin, and a
 * glow that also colors the whole screen. */
void shock_cannon_muzzle_light_draw(Moby *moby) {
    Quad quad;
    vu0_q start, muzzle, center, up, eye, arm, middle, view, side, tip, blade_side, lanes, normal, across, blade, end;
    Vars *vars;
    f32 alpha, width;
    s32 acc, i, n, vf15;

    if (moby == NULL || moby->type != 0x1087) {
        return;
    }
    if (moby->state == 0xFE) {
        return;
    }
    if (moby->state == 0xFD) {
        return;
    }
    vars = moby->vars;
    if (vars->holder == NULL) {
        return;
    }
    if (vars->holder->methods->get_view(vars->holder) != current_view) {
        return;
    }
    start = moby->position;
    for (n = 3; n != -1; n--) {
    }
    muzzle = start;
    moby_joint_world_position(moby, 0, &muzzle);
    center = muzzle;
    up = gravity_get_direction(center, 1);
    eye = unit(vu0_sub_xyz(cameras[0], center));
    if (vars->star_frames != 0) {
        f32 step = 0.7853982f;
        f32 power = (f32)vars->star_frames * vars->star_step;

        quad_set_texture_state(&quad, 0xA, 1, 0x80);
        set_color(&quad, ((s32)(power * 164.0f) << 24) | 0x2040FF);
        quad.uv[0][0] = 0.5f;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 0.5f;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 1.0f;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f;
        quad.uv[3][1] = 1.0f;
        arm = vu0_scale_xyz(up, vu0_load_x(muzzle_star_ray_length));
        arm = turned(arm, eye, vars->star_angle);
        for (i = 0; i < 8; i++) {
            side = cross_of(&eye, &arm);
            side = vu0_resize_own(side, muzzle_star_base_width);
            quad.v[0] = vu0_add_xyz(center, side);
            quad.v[1] = vu0_sub_xyz(center, side);
            side = vu0_scale_xyz(side, vu0_float_x(muzzle_star_tip_width / muzzle_star_base_width));
            tip = vu0_add_xyz(center, arm);
            quad.v[2] = vu0_add_xyz(tip, side);
            quad.v[3] = vu0_sub_xyz(tip, side);
            gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
            if (i < 7) {
                arm = turned(arm, eye, step);
            }
        }
    }
    alpha = (f32)vars->beam_frames * vars->beam_step;
    spin(&vars->spin[0], muzzle_blade_spin_first * 0.017453292f);
    spin(&vars->spin[1], muzzle_blade_spin_second * 0.017453292f);
    quad_set_texture_state(&quad, 0x3D, 1, 0x80);
    set_color(&quad, ((s32)(alpha * 15.0f) << 24) | 0x8080FF);
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    copy_to(&middle, vu0_add_xyz(center, vu0_scale_xyz(vars->direction, vu0_float_x(alpha * -10.0f + 10.0f))));
    view = unit(vu0_sub_xyz(cameras[0], middle));
    lanes = vu0_c60_apart_acc(vars->spin[0] * 0.5f, vf15, acc);
    side = vu0_sub_y_w(vu0_axis_xyz(view, lanes), vu0_clear(), lanes);
    normal = vu0_cross_acc(view, up, view, acc);
    across = cross_of(&normal, &view);
    turn_by(&blade, &across, &side);
    width = muzzle_blade_faded_width + (muzzle_blade_full_width - muzzle_blade_faded_width) * alpha;
    {
        vu0_q sized = vu0_resize_own(blade, width);

        copy_vec(&blade, &sized);
    }
    blade_side = cross_of(&view, &blade);
    blade_side = vu0_resize_own(blade_side, width);
    set_corners(&quad, &middle, &blade, &blade_side, &end);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    side = vu0_axis_quat(view, vars->spin[1] * 0.5f);
    turn_by(&blade, &across, &side);
    copy_to(&blade, vu0_scale_xyz(blade, vu0_float_x(width)));
    blade_side = cross_of(&view, &blade);
    blade_side = vu0_resize_own(blade_side, width);
    set_corners(&quad, &middle, &blade, &blade_side, &end);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    if (vars->glow_frames != 0) {
        alpha = (f32)vars->glow_frames * vars->glow_step;
        quad_set_texture_state(&quad, 0xB, 4, 0x80);
        set_color(&quad, ((s32)(alpha * 255.0f) << 24) | 0x808080);
        middle = vu0_add_xyz(cameras[0], vu0_scale_xyz(eye, vu0_const_x(0xBDCCCCCD)));
        blade_side = vu0_cross_acc(eye, up, eye, acc);
        {
            vu0_q sized = vu0_resize_own(blade_side, muzzle_glow_size);

            copy_vec(&blade_side, &sized);
        }
        blade = cross_of(&blade_side, &eye);
        blade = vu0_resize_own(blade, muzzle_glow_size);
        set_corners(&quad, &middle, &blade, &blade_side, &end);
        gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
        set_color(&quad, ((s32)(muzzle_screen_tint_alpha * alpha) << 24) | 0x808080);
        gs_set_register_cached(quad_corners, 0x42, 0x48, 0);
        draw_screen_rect(0, display_settings.height, 0, display_settings.width, quad.color[0]);
    }
}

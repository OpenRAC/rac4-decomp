/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

/* What the object keeps for itself. */
typedef struct {
    s32 flags;
    s16 life;
    u8 pad6[0xA - 0x6];
    u8 kind;
} Vars;

/* An object. */
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x70 - 0x20];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[3];
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern f32 lerp_float(f32 first, f32 last, f32 fraction);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern u8 strip_texcoord_sets[];
extern vu0_q camera_position;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Stores a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Copies a vector. */
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The sum of two vectors. */
static __inline__ void add_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q r;

    copy_to(&r, a);
    *out = vu0_add_xyz(r, *b);
}

/* x, y and z times the x of another vector. */
static __inline__ void scale_to(vu0_q *out, const vu0_q *v, const vu0_q *scale) {
    vu0_q r;

    copy_to(&r, v);
    *out = vu0_scale_xyz(r, *scale);
}

/* The sum of two vectors, by value. */
static __inline__ vu0_q sum_of(vu0_q a, vu0_q b) {
    vu0_q r, out;

    add_to(&r, &a, &b);
    copy_to(&out, &r);
    return out;
}

/* Puts the cosine into w of a quaternion. */
static __inline__ void set_w_to(vu0_q *out, const vu0_q *v, const vu0_q *zero, const vu0_q *x) {
    *out = vu0_sub_y_w(*v, *zero, *x);
}

/* A vector of zeros. */
static __inline__ void clear_to(vu0_q *out) {
    *out = vu0_clear();
}

/* The sine and the cosine of half an angle. */
static __inline__ void sin_cos_to(vu0_q *out, const f32 *angle) {
    s32 vf15;

    *out = vu0_c60_apart(*angle * 0.5f, vf15);
}

/* The quaternion of a turn about a unit axis, by address. */
static __inline__ void quat_to(vu0_q *out, const vu0_q *axis, const f32 *angle) {
    vu0_q lanes, v, zero;

    sin_cos_to(&lanes, angle);
    scale_to(&v, axis, &lanes);
    clear_to(&zero);
    set_w_to(out, &v, &zero, &lanes);
}

/* The quaternion of a turn about an axis of any length. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = axis;

    vu0_normalize(&unit);
    quat_to(quat, &unit, &angle);
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q v, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(v, vu0_scale_by_word(quat, vu0_root2_word()));
}

/* Draws a strip of light between two points, facing the viewer. */
static __inline__ void draw_strip(const vu0_q *viewer, const vu0_q *from, const vu0_q *to, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(*viewer, *from);
    vu0_q along = vu0_sub_xyz(*to, *from);
    vu0_q t, lift, side, near_side, far_side;

    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    quad_corners[0] = sum_of(*from, near_side);
    quad_corners[1] = sum_of(*from, far_side);
    quad_corners[2] = sum_of(*to, near_side);
    quad_corners[3] = sum_of(*to, far_side);
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* FAKEMATCH: the disc saves $s4, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void ray_flash_draw_rays(Moby *moby) __attribute__((register_precision(s4, 128)));

/* Draws the rays around an object's axis: three long ones or six short ones, which fade and change their length with its life. */
void ray_flash_draw_rays(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q from, to, center, axis;
    vu0_q ray;
    f32 fade, near, far, width, step, first;
    const vu0_q *viewer;
    s32 color;
    s32 count;
    s32 i;

    if (vars->flags & 2) {
        return;
    }
    fade = (f32)vars->life / 15.0f;
    axis = moby->axes[0];
    color = ((s32)(fade * 255.0f) << 24) | 0x808080;
    if (vars->kind == 1) {
        center = moby->position;
        center = vu0_add_xyz(center, vu0_scale_xyz(vu0_scale_xyz(axis, vu0_const_x(0x3E4CCCCD)), vu0_float_x(moby->scale)));
        near = 0.3f;
        count = 3;
        far = 6.0f;
        width = 3.0f;
        step = 2.0943952f;
        first = 3.1415927f;
    } else {
        center = moby->position;
        center = vu0_add_xyz(center, vu0_scale_xyz(vu0_scale_xyz(axis, vu0_const_x(0xC04CCCCD)), vu0_float_x(moby->scale)));
        count = 6;
        near = 1.0f;
        far = 5.0f;
        width = 1.0f;
        step = 1.0471976f;
        first = 0.0f;
    }
    near *= moby->scale;
    far = lerp_float(far * 1.25f, far * 0.75f, fade) * moby->scale;
    width = lerp_float(width * 0.75f, width * 1.25f, fade) * moby->scale;
    for (i = 0; i < count; i++) {
        turn_about(&ray, moby->axes[2], axis, step * (f32)i + first);
        from = vu0_scale_xyz(ray, vu0_float_x(near));
        to = vu0_scale_xyz(ray, vu0_float_x(far));
        from = vu0_add_xyz(center, from);
        to = vu0_add_xyz(center, to);
        viewer = &camera_position;
        quad_colors.colors[0] = color;
        quad_colors.colors[1] = color;
        quad_colors.colors[2] = color;
        quad_colors.colors[3] = color;
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
        gs_set_texture(&quad_corners, 0x3F);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        draw_strip(viewer, &from, &to, width, 0.0f);
    }
}

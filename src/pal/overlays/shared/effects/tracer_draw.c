/* cflags: @divpad -mvu0-use-vf0-vf11 -G16 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

/* What the object keeps for itself. */
typedef struct {
    vu0_q direction;
    u8 pad10[0x60 - 0x10];
    s32 color_mode;
    u8 pad64[0x70 - 0x64];
    vu0_q position;
    u8 pad80[0xA4 - 0x80];
    f32 angle;
    s32 age;
    f32 reach;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

typedef struct {
    f32 x, y;
} TexCoord;

/* What the squares are drawn from. */
typedef struct {
    vu0_q *corners;
    u32 *colors;
    TexCoord *texcoords;
} Square;

extern Square D_L00_00222350;
extern vu0_q D_L00_0022CAC0[];
extern vu0_q camera_basis[];
extern vu0_q unit_square_corners_pal[];
extern u8 strip_texcoord_sets_pal[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern f32 angle_add_pal(f32, f32);
extern s32 color_cycle_get(s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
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

/* The sine and the cosine of an angle. */
static __inline__ f32 sin_cos(f32 angle, f32 *cosine) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *cosine = pair[1];
    return pair[0];
}

/* The quaternion of a turn about a unit axis, by address. */
static __inline__ void quat_to(vu0_q *out, const vu0_q *axis, const f32 *angle) {
    vu0_q lanes, v, zero;

    sin_cos_to(&lanes, angle);
    v = vu0_axis_xyz(*axis, lanes);
    clear_to(&zero);
    set_w_to(out, &v, &zero, &lanes);
}

/* The same, by address. */
static __inline__ void root2_to(vu0_q *out, const vu0_q *quat) {
    *out = vu0_scale_root2_apart(*quat);
}

/* The camera's axes turned about the first one, two of them scaled, and put a little in front of a point. */
static __inline__ void face(vu0_q *out, const vu0_q *position, f32 angle, f32 size, f32 lift) {
    vu0_q quat, turn, r, x, y, z, scale;
    s32 acc;

    quat_to(&quat, &camera_basis[0], &angle);
    root2_to(&turn, &quat);
    r = vu0_spin_acc(camera_basis[0], turn, acc);
    copy_to(&x, &r);
    root2_to(&turn, &quat);
    r = vu0_spin_acc(camera_basis[1], turn, acc);
    copy_to(&y, &r);
    root2_to(&turn, &quat);
    r = vu0_spin_acc(camera_basis[2], turn, acc);
    copy_to(&z, &r);
    scale = vu0_float_x(size);
    scale_to(&y, &y, &scale);
    scale_to(&z, &z, &scale);
    out[3] = vu0_set_w(sum_of(vu0_resize_acc(x, -lift, acc), *position), vu0_w_bits(0x3F800000));
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

/* Corner i of the square. */
static __inline__ void corner_to(vu0_q *out, s32 i) {
    *out = unit_square_corners_pal[i];
}

/* Corner i of the square, from v through a matrix. */
static __inline__ void put(s32 i, vu0_q v, vu0_q first, const vu0_q *m) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(v, first, m[1], m[2], m[3], acc);
    D_L00_00222350.corners[i] = r[0];
}

/* Draws a square at a point, turned to the camera. */
static __inline__ void draw_square(const vu0_q *position, f32 angle, f32 size, f32 lift) {
    vu0_q m[4];
    s32 i;

    face(m, position, angle, size, lift);
    for (i = 0; i < 4; i++) {
        const vu0_q *p = m;
        vu0_q v;

        corner_to(&v, i);
        put(i, v, m[0], p);
    }
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
}

/* Draws a strip along a line that faces the camera. */
static __inline__ void draw_line(const vu0_q *from, const vu0_q *to, f32 width) {
    f32 height = 0.0f;
    vu0_q saved[2];
    vu0_q eye, along;
    s32 acc;
    vu0_q t, lift, side, near_side, far_side;

    eye = vu0_sub_xyz(D_L00_0022CAC0[0], *from);
    along = vu0_sub_xyz(*to, *from);
    t = vu0_cross_acc(along, eye, along, acc);
    t = vu0_resize_after_in(t, fabs_asm(width), saved, acc);
    side = t;
    copy_to(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    D_L00_00222350.corners[0] = vu0_add_xyz(*from, near_side);
    D_L00_00222350.corners[1] = vu0_add_xyz(*from, far_side);
    D_L00_00222350.corners[2] = vu0_add_xyz(*to, near_side);
    D_L00_00222350.corners[3] = vu0_add_xyz(*to, far_side);
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
}

/* Colours both ends of the strip. */
static __inline__ void set_colors(u32 first, u32 second) {
    D_L00_00222350.colors[0] = first;
    D_L00_00222350.colors[1] = first;
    D_L00_00222350.colors[2] = second;
    D_L00_00222350.colors[3] = second;
}

/* FAKEMATCH: the disc saves $s2, $s4 and $s5, which hold the word of the root of 2, with sq. The word is a 32-bit variable (its daddu
 * copies show it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both.
 * The compiler drops the first attribute of a list, so $s2 is named twice. */
void tracer_draw(Moby *moby) __attribute__((register_precision(s2, 128))) __attribute__((register_precision(s2, 128))) __attribute__((register_precision(s4, 128))) __attribute__((register_precision(s5, 128)));





/* Draws a beam of two crossing strips from an object to its target, and a row of fading rings along the way. */
void tracer_draw(Moby *moby) {
    Vars *vars = moby->vars;
    f32 fade = 1.0f;
    s32 age = vars->age * 60 / 50;
    vu0_q direction, place, step;
    u32 near_color, far_color;
    f32 sine, cosine;
    s32 i;

    if (age >= 16) {
        fade -= (f32)(age - 15) / 15.0f;
    }
    if (fade < 0.0f) {
        return;
    }
    near_color = 0xC0603040;
    far_color = 0xC0304060;
    fade *= 1.5f;
    vars->angle = angle_add_pal(vars->angle, 0.12566371f);
    sine = sin_cos(vars->angle, &cosine);
    if (vars->color_mode == 2) {
        near_color = color_cycle_get(0xC0);
        far_color = near_color;
    }
    set_colors(near_color, far_color);
    gs_set_texture_pal(&D_L00_00222350, 0x2C);
    gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
    copy_aligned(D_L00_00222350.texcoords, entry(strip_texcoord_sets_pal, 1), 0x20);
    draw_line(&vars->position, &moby->position, fade * sine * 0.15f);
    set_colors(far_color, near_color);
    gs_set_texture_pal(&D_L00_00222350, 0x2C);
    gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
    copy_aligned(D_L00_00222350.texcoords, entry(strip_texcoord_sets_pal, 1), 0x20);
    draw_line(&vars->position, &moby->position, fade * cosine * 0.15f);
    copy_to(&place, &vars->position);
    copy_to(&direction, &vars->direction);
    vu0_normalize(&direction);
    step = direction;
    step = vu0_scale_xyz(step, vu0_lit_x(1.75f));
    for (i = 0; i < 5; i++) {
        s32 left = age - i;
        s32 alpha;
        u32 color;
        f32 size;

        add_to(&place, &place, &step);
        if (left > 20) {
            continue;
        }
        if (vars->reach < (f32)i * 1.75f) {
            continue;
        }
        if (left < 0) {
            left = 0;
        }
        size = (f32)left * 3.0f / 30.0f + 0.25f;
        alpha = 0xF0 - left * 12;
        color = 0x603040;
        color |= alpha << 24;
        if (vars->color_mode == 2) {
            color = color_cycle_get(alpha);
        }
        set_colors(color, color);
        gs_set_texture_pal(&D_L00_00222350, 0x2A);
        gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
        copy_aligned(D_L00_00222350.texcoords, entry(strip_texcoord_sets_pal, 1), 0x20);
        draw_square(&place, (f32)(i * 20) * 0.017453292f, size, 0.0f);
    }
}

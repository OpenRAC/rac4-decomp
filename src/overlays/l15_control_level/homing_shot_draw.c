/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q position;
    u8 pad10[0x10];
    s32 life;
    f32 angle;
    f32 radius;
    u8 pad2C[0x38 - 0x2C];
    f32 roll;
    u8 pad3C[0x50 - 0x3C];
    vu0_q trail[4];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x6A - 0x20];
    u16 age;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
} Moby;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    vu0_q position;
    u8 pad10[0x470 - 0x10];
} Camera;

typedef struct {
    vu0_q rows[3];
    u8 pad30[0x470 - 0x30];
} Axes;

extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    s32 (*texcoords)[2];
} quad_colors;
extern vu0_q camera_eye_position;
extern Camera view_cameras[];
extern Axes D_0022CF50[];
extern s32 current_view;
extern u8 billboard_texture_coords[];
extern vu0_q billboard_corner_offsets[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern s32 color_mix(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern f32 rand_angle(void);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ void set_colors(s32 color) {
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
}

/* v with w = 1. */
static __inline__ vu0_q set_w1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* v turned by a unit quaternion. */
static __inline__ vu0_q turn(vu0_q v, vu0_q quat, s32 *acc) {
    return vu0_spin_acc(v, vu0_scale(quat, vu0_root2_x()), *acc);
}

/* The same behind a cross product that shares its ACC variable. */
static __inline__ vu0_q turn_on(vu0_q v, vu0_q quat, s32 *acc) {
    return vu0_spin_on_acc(v, vu0_scale(quat, vu0_root2_x()), *acc);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* The point at v turned and moved by m. */
static __inline__ void put_at(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *out = r[0];
}

/* Puts the four corners of a sprite, turned about the line of sight. */
static __inline__ void place_turned(const vu0_q *at, f32 size, f32 depth, f32 angle) {
    vu0_q m[4];
    vu0_q view, side, up, quat, right;
    s32 i, acc;

    view = vu0_sub_xyz(camera_eye_position, *at);
    vu0_normalize(&view);
    quat = vu0_axis_quat(view, angle * 0.5f);
    side = cross(view, D_0022CF50[current_view].rows[0], view, &acc);
    up = cross(side, view, side, &acc);
    view = turn_on(view, quat, &acc);
    side = turn(side, quat, &acc);
    up = turn(up, quat, &acc);
    side = vu0_resize_at_acc(&side, size, &acc);
    right = side;
    side = vu0_resize_at_acc(&up, size, &acc);
    up = side;
    side = vu0_resize_at_acc(&view, depth, &acc);
    side = set_w1(vu0_add_xyz(side, *at));
    set_rows(m, view, right, up, side);
    for (i = 0; i < 4; i++) {
        put_at(&quad_corners[i], &billboard_corner_offsets[i], m);
    }
}

/* A point on a circle around the origin. */
static __inline__ vu0_q polar(f32 angle, f32 radius) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    return vu0_join(vu0_quad_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const_q(0, 0));
}

/* A row of a matrix; its w is 0. */
static __inline__ vu0_q row(f32 x, f32 y, f32 z) {
    vu0_q zw = vu0_z_and_zero(z);
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, zw);
}

/* The sine and the cosine of an angle. */
#define SIN_COS(angle, sine, cosine)              \
    {                                             \
        vu0_q lanes = vu0_call_c60(angle, vf15);  \
        pair.f[0] = vec_x(lanes);                 \
        pair.f[1] = vec_x(__builtin_prot3w(lanes)); \
        sine = pair.f[0];                         \
        cosine = pair.f[1];                       \
    }

/* Rows 0 to 2 of the matrix of three turns, about x, y and z. A macro: the angles stay floats in memory. */
#define SET_TURNS(m, angles)                                           \
    {                                                                  \
        Vec pair;                                                      \
        s32 vf15;                                                      \
        f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;                        \
                                                                       \
        SIN_COS((angles)[0], sx, cx);                                  \
        SIN_COS((angles)[1], sy, cy);                                  \
        SIN_COS((angles)[2], sz, cz);                                  \
        sxsy = sx * sy;                                                \
        cxsy = cx * sy;                                                \
        m[0] = row(cy * cz, cy * sz, -sy);                             \
        m[1] = row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx); \
        m[2] = row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy); \
    }

/* A row of a matrix times a size. */
static __inline__ vu0_q sized(const vu0_q *row, const f32 *size) {
    return vu0_scale_xyz(*row, vu0_float_x(*size));
}

/* Sizes and moves the matrix of a sprite; its first row stands across it. */
static __inline__ void set_place(vu0_q *m, const f32 *size, const vu0_q *at) {
    m[3] = vu0_unit_r();
    m[1] = sized(&m[1], size);
    m[2] = sized(&m[2], size);
    m[3] = *at;
}

/* Puts corner i of a sprite, turned and moved by m; nothing without a matrix.
 * FAKEMATCH: m is never null here and cse folds the test. The test ends cse's block, so the rows are read through m, as on the disc
 * (m is a register of its own, copied in front of the loop); without it they are read at $sp + N. */
static __inline__ void put_corner(s32 i, const vu0_q *m) {
    vu0_q r[1];

    if (!m) {
        return;
    }
    r[0] = vu0_turn4(billboard_corner_offsets[i], m);
    quad_corners[i] = r[0];
}

/* Puts the four corners of a sprite that lies flat, turned about its axis. */
static __inline__ void place_flat(const vu0_q *at, f32 size, const Vec *turn) {
    vu0_q m[4];
    s32 i;

    SET_TURNS(m, turn->f);
    set_place(m, &size, at);
    for (i = 0; i < 4; i++) {
        put_corner(i, m);
    }
}

/* Stores a point of the ribbon and its copy. */
static __inline__ void put_twice(s32 at, s32 edge, const vu0_q *v) {
    vu0_q *out = &quad_corners[edge];

    quad_corners[at] = *v;
    *out = quad_corners[at];
}

/* Half the width of the ribbon at a point: across the way and the line of sight. */
static __inline__ vu0_q side_of(vu0_q at, vu0_q next, f32 width) {
    vu0_q way, view, side;
    s32 acc;

    way = vu0_sub_xyz(next, at);
    view = vu0_sub_xyz(view_cameras[current_view].position, at);
    side = cross(view, way, view, &acc);
    return vu0_resize_copy(side, width);
}

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void homing_shot_draw(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Draws a shot: two sprites that face the camera, turned and sized at random, a flat one beside
 * them that fades, and the ribbon behind it.
 * place is read before it is set, as on the disc: only its w is left, which is set to 1 further down. */
void homing_shot_draw(Moby *moby) {
    Vars *pvars = moby->vars;
    f32 fade, size, angle, spin;
    vu0_q place, side;
    s32 i;

    if (pvars == 0) {
        return;
    }
    fade = (f32)moby->age / (f32)pvars->life;
    fade = fade > 1.0f ? 1.0f : fade;
    fade = fade < 0.0f ? 0.0f : fade;
    gs_set_texture(&quad_corners, 0x31);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    copy_aligned(quad_colors.texcoords, entry(billboard_texture_coords, 3), 0x20);
    set_colors(0xC0C04020);
    size = rand_range(0.3f, 0.35f);
    spin = rand_angle();
    place_turned(&moby->position, size, size * 0.5f, spin);
    draw_buffers_submit_quad(&quad_corners, 1);
    set_colors(0x80802010);
    size *= rand_range(2.0f, 3.0f);
    angle = rand_angle();
    place_turned(&moby->position, size, size * 0.5f, angle);
    draw_buffers_submit_quad(&quad_corners, 1);
    place = vu0_set_xyz(place, polar(pvars->angle, pvars->radius * (1.0f - fade)));
    place = vu0_add_xyz(place, pvars->position);
    {
        Vec turn;

        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        gs_set_texture(&quad_corners, 0x27);
        set_colors(color_mix(0x6000C0C0, 0xFF0000FF, fade));
        copy_aligned(quad_colors.texcoords, entry(billboard_texture_coords, 3), 0x20);
        size = lerp_float(1.0f, 0.666f, fade);
        place = vu0_set_w(place, vu0_w_bits(0x3F800000));
        turn.f[0] = pvars->roll;
        turn.f[1] = 1.57079f;
        turn.f[2] = 0.0f;
        turn.f[3] = 1.0f;
        place_flat(&place, size, &turn);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
    gs_set_texture(&quad_corners, 0x16);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    put_twice(9, 1, &moby->position);
    put_twice(11, 3, &pvars->trail[0]);
    put_twice(13, 5, &pvars->trail[1]);
    put_twice(15, 7, &pvars->trail[2]);
    put_twice(17, 8, &pvars->trail[3]);
    side = side_of(moby->position, pvars->trail[0], 0.3f);
    quad_corners[0] = vu0_add_xyz(moby->position, side);
    quad_corners[10] = vu0_sub_xyz(moby->position, side);
    side = side_of(pvars->trail[0], pvars->trail[1], 0.22500001f);
    quad_corners[2] = vu0_add_xyz(pvars->trail[0], side);
    quad_corners[12] = vu0_sub_xyz(pvars->trail[0], side);
    side = side_of(pvars->trail[1], pvars->trail[2], 0.15f);
    quad_corners[4] = vu0_add_xyz(pvars->trail[1], side);
    quad_corners[14] = vu0_sub_xyz(pvars->trail[1], side);
    side = side_of(pvars->trail[2], pvars->trail[3], 0.075f);
    quad_corners[6] = vu0_add_xyz(pvars->trail[2], side);
    quad_corners[16] = vu0_sub_xyz(pvars->trail[2], side);
    quad_colors.colors[1] = quad_colors.colors[9] = quad_colors.colors[3] = quad_colors.colors[11] =
        quad_colors.colors[5] = quad_colors.colors[13] = quad_colors.colors[7] = quad_colors.colors[15] =
        quad_colors.colors[8] = quad_colors.colors[17] = 0x80C04020;
    quad_colors.colors[0] = quad_colors.colors[2] = quad_colors.colors[4] = quad_colors.colors[6] =
        quad_colors.colors[10] = quad_colors.colors[12] = quad_colors.colors[14] = quad_colors.colors[16] = 0x00C04020;
    for (i = 0; i < 18; i++) {
        quad_colors.texcoords[i][0] = 0;
        quad_colors.texcoords[i][1] = 0;
    }
    draw_buffers_submit(&quad_corners, 0x12, 1, 1);
}

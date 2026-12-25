/* Not matching yet: SIZE ours 3792 / disc 3800 (tools/try_func.py func_L15_004E7E18 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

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

extern vu0_q *D_00222490;
extern struct {
    s32 *colors;
    s32 (*texcoords)[2];
} D_00222494;
extern vu0_q D_0022CCC0;
extern Camera D_0022CD80[];
extern Axes D_0022CF50[];
extern s32 D_0021DD9C;
extern u8 D_003AAEA0[];
extern vu0_q D_003AAE60[];

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_004725D8(f32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern f32 func_00472690(void);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ void set_colors(s32 color) {
    D_00222494.colors[0] = color;
    D_00222494.colors[1] = color;
    D_00222494.colors[2] = color;
    D_00222494.colors[3] = color;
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

    view = vu0_sub_xyz(D_0022CCC0, *at);
    vu0_normalize(&view);
    quat = vu0_axis_quat(view, angle * 0.5f);
    side = cross(view, D_0022CF50[D_0021DD9C].rows[0], view, &acc);
    up = cross(side, view, side, &acc);
    view = turn(view, quat, &acc);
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
        put_at(&D_00222490[i], &D_003AAE60[i], m);
    }
}

/* A point on a circle around the origin. */
static __inline__ vu0_q polar(f32 angle, f32 radius) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    return vu0_join(vu0_quad_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const_q(0, 0));
}

#define UNIT vu0_unit_r()
/* A row of a matrix; its w is 0. */
static __inline__ vu0_q row(f32 x, f32 y, f32 z) {
    vu0_q zw = vu0_z_and_zero(z);
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, zw);
}

static __inline__ void put_corners(const vu0_q *m) { s32 i; for (i = 0; i < 4; i++) { put_at(&D_00222490[i], &D_003AAE60[i], m); } }
static __inline__ vu0_q sized(const vu0_q *v, f32 x) { return vu0_scale_xyz(*v, vu0_float_x(x)); }
static __inline__ vu0_q sizedr(const vu0_q *v, const f32 *x) { return vu0_scale_xyz(*v, vu0_float_x(*x)); }
static __inline__ void sized_to(vu0_q *o, const vu0_q *v, f32 x) { *o = vu0_scale_xyz(*v, vu0_float_x(x)); }
static __inline__ void p_all(vu0_q *m, f32 x, vu0_q at) { m[3] = UNIT; m[1] = sized(&m[1], x); m[2] = sized(&m[2], x); m[3] = at; }
static __inline__ void p_alls(vu0_q *m, f32 x, vu0_q at) { m[3] = UNIT; sized_to(&m[1], &m[1], x); sized_to(&m[2], &m[2], x); m[3] = at; }
static __inline__ void p_allr(vu0_q *m, const f32 *x, const vu0_q *at) { m[3] = UNIT; m[1] = sizedr(&m[1], x); m[2] = sizedr(&m[2], x); m[3] = *at; }
static __inline__ void p_rows(vu0_q *m, f32 x) { m[3] = UNIT; m[1] = sized(&m[1], x); m[2] = sized(&m[2], x); }
static __inline__ void p_two(vu0_q *m, f32 x) { m[1] = sized(&m[1], x); m[2] = sized(&m[2], x); }
static __inline__ void p_one(vu0_q *m, s32 i, const vu0_q *v, f32 x) { m[i] = vu0_scale_xyz(*v, vu0_float_x(x)); }
static __inline__ void scale_into(vu0_q *o, const vu0_q *m, f32 x) { o[1] = vu0_scale_xyz(m[1], vu0_float_x(x)); o[2] = vu0_scale_xyz(m[2], vu0_float_x(x)); }
static __inline__ void scale_ref(vu0_q *o, const vu0_q *v, const f32 *x) { *o = vu0_scale_xyz(*v, vu0_float_x(*x)); }
static __inline__ void place_both(vu0_q *o, const vu0_q *m, const f32 *x, const vu0_q *at) { vu0_store_unit(&o[3]); o[1] = vu0_scale_xyz(m[1], vu0_float_x(*x)); o[2] = vu0_scale_xyz(m[2], vu0_float_x(*x)); o[3] = *at; }
static __inline__ void place_from2(vu0_q *m, vu0_q y, vu0_q z, f32 x, vu0_q at) { vu0_store_unit(&m[3]); m[1] = vu0_scale_xyz(y, vu0_float_x(x)); m[2] = vu0_scale_xyz(z, vu0_float_x(x)); m[3] = at; }
static __inline__ void place_rows(vu0_q *m, f32 x, vu0_q at) { m[1] = vu0_scale_xyz(m[1], vu0_float_x(x)); m[2] = vu0_scale_xyz(m[2], vu0_float_x(x)); m[3] = at; }
static __inline__ void place_all(vu0_q *m, f32 x, vu0_q at) { vu0_store_unit(&m[3]); m[1] = vu0_scale_xyz(m[1], vu0_float_x(x)); m[2] = vu0_scale_xyz(m[2], vu0_float_x(x)); m[3] = at; }
static __inline__ void place_ref(vu0_q *m, const f32 *x, const vu0_q *at) { vu0_store_unit(&m[3]); m[1] = vu0_scale_xyz(m[1], vu0_float_x(*x)); m[2] = vu0_scale_xyz(m[2], vu0_float_x(*x)); m[3] = *at; }
static __inline__ void place_from(vu0_q *o, const vu0_q *m, f32 x, vu0_q at) { vu0_store_unit(&o[3]); o[1] = vu0_scale_xyz(m[1], vu0_float_x(x)); o[2] = vu0_scale_xyz(m[2], vu0_float_x(x)); o[3] = at; }
static __inline__ void scale_unit(vu0_q *m, f32 x) { vu0_store_unit(&m[3]); m[1] = vu0_scale_xyz(m[1], vu0_float_x(x)); m[2] = vu0_scale_xyz(m[2], vu0_float_x(x)); }
static __inline__ void unit_to(vu0_q *m) { vu0_store_unit(m); }
static __inline__ void unit_row(vu0_q *m) { m[3] = UNIT; }
static __inline__ void scale_to(vu0_q *o, vu0_q v, f32 x) { *o = vu0_scale_xyz(v, vu0_float_x(x)); }
static __inline__ void scale_at(vu0_q *o, const vu0_q *v, f32 x) { *o = vu0_scale_xyz(*v, vu0_float_x(x)); }
static __inline__ void scale_row(vu0_q *m, s32 i, f32 x) { m[i] = vu0_scale_xyz(m[i], vu0_float_x(x)); }
static __inline__ void scale_all(vu0_q *m, vu0_q y, vu0_q z, f32 x) { m[1] = vu0_scale_xyz(y, vu0_float_x(x)); m[2] = vu0_scale_xyz(z, vu0_float_x(x)); }
static __inline__ void set_to(vu0_q *o, vu0_q v) { *o = v; }
static __inline__ void set_row(vu0_q *m, s32 i, vu0_q v) { m[i] = v; }
/* The sine and the cosine of an angle. */
#define LANES(x) { vu0_q q_ = vu0_call_c60(x, vf15); pair.f[0] = vec_x(q_); pair.f[1] = vec_x(__builtin_prot3w(q_)); }

/* Sizes and moves the matrix of a sprite; its first row stands across it. */
static __inline__ void set_place(vu0_q *m, f32 size, vu0_q at) {
    vu0_store_unit(&m[3]);
    m[1] = vu0_scale_xyz(m[1], vu0_float_x(size));
    m[2] = vu0_scale_xyz(m[2], vu0_float_x(size));
    m[3] = at;
}

/* The matrix of three turns, about x, y and z. */
#define TURNS(a) { Vec pair; s32 vf15; f32 s0, c0, s1, c1, s2, c2; \
    LANES((a)[0]); s0 = pair.f[0]; c0 = pair.f[1]; LANES((a)[1]); s1 = pair.f[0]; c1 = pair.f[1]; LANES((a)[2]); s2 = pair.f[0]; c2 = pair.f[1]; \
    m[0] = row(c1 * c2, c1 * s2, -s1); \
    m[1] = row(c2 * (s0 * s1) - c0 * s2, c0 * c2 + s0 * s1 * s2, c1 * s0); \
    m[2] = row(c0 * s1 * c2 + s0 * s2, -c2 * s0 + c0 * s1 * s2, c0 * c1); }

/* Puts the four corners of a sprite that lies flat, turned about its axis. */
static __inline__ vu0_q turn4_at(const vu0_q *v, const vu0_q *m) { return vu0_turn4(*v, m); }
static __inline__ void turn4_to(vu0_q *r, const vu0_q *v, const vu0_q *m) { *r = vu0_turn4(*v, m); }
static __inline__ void put_a(vu0_q *out, const vu0_q *v, const vu0_q *m) { vu0_q r[1]; r[0] = turn4_at(v, m); *out = r[0]; }
static __inline__ void put_b(vu0_q *out, const vu0_q *v, const vu0_q *m) { vu0_q r[1]; turn4_to(r, v, m); *out = r[0]; }
static __inline__ void put_c(vu0_q *out, const vu0_q *v, const vu0_q *m) { vu0_q r; turn4_to(&r, v, m); *out = r; }
static __inline__ void put_d(s32 i, const vu0_q *m) { vu0_q r[1]; r[0] = vu0_turn4(D_003AAE60[i], m); D_00222490[i] = r[0]; }
static __inline__ void put_e(vu0_q *out, const vu0_q *v, const vu0_q *m) { vu0_q r[1]; r[0] = vu0_turn4_self(*v, m); *out = r[0]; }
static __inline__ void put_f(vu0_q *out, const vu0_q *v, vu0_q *m) { vu0_q r[1]; r[0] = vu0_turn4(*v, m); *out = r[0]; }
static __inline__ vu0_q szw(const vu0_q *v, vu0_q x) { return vu0_scale_xyz(*v, x); }
static __inline__ void sized_row(vu0_q *m, s32 i, const vu0_q *v, f32 x) { m[i] = vu0_scale_xyz(*v, vu0_float_x(x)); }
static __inline__ void p_mix(vu0_q *m, f32 x, const vu0_q *at) { m[3] = UNIT; m[1] = sized(&m[1], x); m[2] = sized(&m[2], x); m[3] = *at; }
static __inline__ void p_word(vu0_q *m, vu0_q x, const vu0_q *at) { m[3] = UNIT; m[1] = szw(&m[1], x); m[2] = szw(&m[2], x); m[3] = *at; }
static __inline__ void p_wordr(vu0_q *m, f32 x, const vu0_q *at) { m[3] = UNIT; sized_row(m, 1, &m[1], x); sized_row(m, 2, &m[2], x); m[3] = *at; }
static __inline__ void p_rowr(vu0_q *m, f32 x) { m[3] = UNIT; m[1] = sized(&m[1], x); m[2] = sized(&m[2], x); }
static __inline__ vu0_q turn4_rows(vu0_q v, vu0_q x, const vu0_q *m) { s32 acc; return vu0_turn4_row(v, x, m[1], m[2], m[3], acc); }
static __inline__ void place_flat(const vu0_q *at_, f32 size, const Vec *turn) {
    vu0_q m[4];
    vu0_q *rows;
    s32 i;

    TURNS(turn->f);
    rows = m;
    p_allr(m, &size, at_);
    for (i = 0; i < 4; i++) {
        put_d(i, m);
    }

}

/* Stores a point of the ribbon and its copy. */
static __inline__ void put_twice(s32 at, s32 edge, const vu0_q *v) {
    vu0_q *out = &D_00222490[edge];

    D_00222490[at] = *v;
    *out = D_00222490[at];
}

/* Half the width of the ribbon at a point: across the way and the line of sight. */
static __inline__ vu0_q side_of(vu0_q at, vu0_q next, f32 width) {
    vu0_q way, view, side;
    s32 acc;

    way = vu0_sub_xyz(next, at);
    view = vu0_sub_xyz(D_0022CD80[D_0021DD9C].position, at);
    side = cross(view, way, view, &acc);
    return vu0_resize_copy(side, width);
}

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L15_004E7E18(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Draws a shot: two sprites that face the camera, turned and sized at random, a flat one beside them that fades, and the ribbon behind it. */
void func_L15_004E7E18(Moby *moby) {
    Vars *vars = moby->vars;
    f32 fade, size, angle, spin;
    vu0_q place, side;
    s32 color, i;

    if (vars == 0) {
        return;
    }
    fade = (f32)moby->age / (f32)vars->life;
    fade = fade > 1.0f ? 1.0f : fade;
    fade = fade < 0.0f ? 0.0f : fade;
    func_0044D538(&D_00222490, 0x31);
    func_0044D2B8(&D_00222490, 0, 1, 1);
    func_00453718(D_00222494.texcoords, entry(D_003AAEA0, 3), 0x20);
    set_colors(0xC0C04020);
    size = func_004725D8(0.3f, 0.35f);
    spin = func_00472690();
    place_turned(&moby->position, size, size * 0.5f, spin);
    func_0044DAB0(&D_00222490, 1);
    set_colors(0x80802010);
    size *= func_004725D8(2.0f, 3.0f);
    angle = func_00472690();
    place_turned(&moby->position, size, size * 0.5f, angle);
    func_0044DAB0(&D_00222490, 1);
    place = vu0_set_xyz(place, polar(vars->angle, vars->radius * (1.0f - fade)));
    place = vu0_add_xyz(place, vars->position);
    {
    Vec turn;
    func_0044D2B8(&D_00222490, 1, 1, 1);
    func_0044D538(&D_00222490, 0x27);
    set_colors(func_00453C68(0x6000C0C0, 0xFF0000FF, fade));
    func_00453718(D_00222494.texcoords, entry(D_003AAEA0, 3), 0x20);
    size = func_004756D0(1.0f, 0.666f, fade);
    
    place = vu0_set_w(place, vu0_w_bits(0x3F800000));
    turn.f[0] = vars->roll;
    turn.f[1] = 1.57079f;
    turn.f[2] = 0.0f;
    turn.f[3] = 1.0f;
    place_flat(&place, size, &turn);
    func_0044DAB0(&D_00222490, 1);
    func_0044D538(&D_00222490, 0x16);
    func_0044D2B8(&D_00222490, 1, 1, 1);
    put_twice(9, 1, &moby->position);
    put_twice(11, 3, &vars->trail[0]);
    put_twice(13, 5, &vars->trail[1]);
    put_twice(15, 7, &vars->trail[2]);
    put_twice(17, 8, &vars->trail[3]);
    side = side_of(moby->position, vars->trail[0], 0.3f);
    D_00222490[0] = vu0_add_xyz(moby->position, side);
    D_00222490[10] = vu0_sub_xyz(moby->position, side);
    side = side_of(vars->trail[0], vars->trail[1], 0.22500001f);
    D_00222490[2] = vu0_add_xyz(vars->trail[0], side);
    D_00222490[12] = vu0_sub_xyz(vars->trail[0], side);
    side = side_of(vars->trail[1], vars->trail[2], 0.15f);
    D_00222490[4] = vu0_add_xyz(vars->trail[1], side);
    D_00222490[14] = vu0_sub_xyz(vars->trail[1], side);
    side = side_of(vars->trail[2], vars->trail[3], 0.075f);
    D_00222490[6] = vu0_add_xyz(vars->trail[2], side);
    D_00222490[16] = vu0_sub_xyz(vars->trail[2], side);
    }
    D_00222494.colors[1] = D_00222494.colors[9] = D_00222494.colors[3] = D_00222494.colors[11] = D_00222494.colors[5] = D_00222494.colors[13] = D_00222494.colors[7] = D_00222494.colors[15] = D_00222494.colors[8] = D_00222494.colors[17] = 0x80C04020;
    D_00222494.colors[0] = D_00222494.colors[2] = D_00222494.colors[4] = D_00222494.colors[6] = D_00222494.colors[10] = D_00222494.colors[12] = D_00222494.colors[14] = D_00222494.colors[16] = 0x00C04020;
    for (i = 0; i < 18; i++) {
        D_00222494.texcoords[i][0] = 0;
        D_00222494.texcoords[i][1] = 0;
    }
    func_0044D938(&D_00222490, 0x12, 1, 1);
}

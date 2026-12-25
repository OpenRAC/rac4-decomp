/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x5F0];
    void *owner;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern void func_0046C880(void *, s32, vu0_q *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);
extern vu0_q *D_00222B10;
extern struct {
    u32 *colors;
    void *texcoords;
} D_00222B14;
extern u8 D_003AC8C0[];
extern vu0_q D_003AC880[];
extern vu0_q D_002301C0;
extern vu0_q D_002301E0[];
extern vu0_q D_00242360;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a strip along a line that faces the camera, with the texture and colors of the context. */
static __inline__ void draw_in(const vu0_q *from, const vu0_q *to, f32 width, vu0_q *saved) {
    f32 height = 0.0f;
    vu0_q eye, along;
    vu0_q t, lift, side, near_side, far_side;

    eye = vu0_sub_xyz(D_002301C0, *from);
    along = vu0_sub_xyz(*to, *from);
    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    D_00222B10[0] = vu0_add_xyz(*from, near_side);
    D_00222B10[1] = vu0_add_xyz(*from, far_side);
    D_00222B10[2] = vu0_add_xyz(*to, near_side);
    D_00222B10[3] = vu0_add_xyz(*to, far_side);
    func_0044DAB0(&D_00222B10, 1);
}

/* The four rows of a matrix: three axes and a place, which becomes a point (w = 1). */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q place) {
    place = vu0_set_w(place, vu0_w_const(0x3F80));
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = place;
}

/* Corner i of the square. */
static __inline__ vu0_q corner(s32 i) {
    return D_003AC880[i];
}

/* A corner turned by the four rows of a square. */
static __inline__ void put(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *rows) {
    vu0_q turned[1];
    s32 acc;

    turned[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
    *out = turned[0];
}

/* Draws a small square at a point, turned to the camera. */
static __inline__ void draw_square(const vu0_q *at, vu0_q size, f32 depth) {
    vu0_q x = D_002301E0[0];
    vu0_q y = D_002301E0[1];
    vu0_q z = D_002301E0[2];
    vu0_q base;
    vu0_q m[4];
    vu0_q *rows;
    s32 i;

    y = vu0_scale_xyz(y, size);
    z = vu0_scale_xyz(z, size);
    rows = m;
    base = vu0_resize_at(&x, -depth);
    base = vu0_add_xyz(base, *at);
    set_rows(rows, x, y, z, base);
    for (i = 0; i < 4; i++) {
        const vu0_q *row = m;

        put(&D_00222B10[i], corner(i), row[0], row);
    }
    func_0044DAB0(&D_00222B10, 1);
}

/* Turns and moves a point by a matrix. */
static __inline__ void turn(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn4_self(*v, m);
}

static __inline__ void move(vu0_q *out, const vu0_q *a, const vu0_q *way, vu0_q k) {
    *out = vu0_add_xyz(*a, vu0_scale_xyz(*way, k));
}

/* Draws the aiming line of an object's weapon as far as the first thing it hits, with a spot of light there. */
void func_L01_0045C4F8(Moby *moby) {
    vu0_q frame[4];
    vu0_q from;
    vu0_q to;
    Vars *vars;
    vu0_q saved[2];
    s32 hit;

    if (moby == 0 || (vars = moby->vars) == 0) {
        return;
    }
    hit = 0;
    func_0046C880(vars->owner, 2, frame);
    from = join(vu0_pair_const_q(0x3E3851EC, 0x3DCCCCCD), vu0_pair_const_q(0, 0x3F800000));
    turn(&from, frame);
    move(&to, &from, &frame[1], vu0_const_x(0xC2800000));
    if (func_00441088(&from, &to, 0, vars->owner, 0)) {
        hit = 1;
        to = D_00242360;
    }
    func_0044D538(&D_00222B10, 0x16);
    func_0044D2B8(&D_00222B10, 1, 1, 1);
    D_00222B14.colors[0] = 0x800000FF;
    D_00222B14.colors[1] = 0x800000FF;
    D_00222B14.colors[2] = 0xFF;
    D_00222B14.colors[3] = 0xFF;
    func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
    draw_in(&from, &to, 0.03f, saved);
    if (hit) {
        func_0044D538(&D_00222B10, 0x31);
        func_0044D2B8(&D_00222B10, 0, 1, 1);
        D_00222B14.colors[0] = 0x80101080;
        D_00222B14.colors[1] = 0x80101080;
        D_00222B14.colors[2] = 0x80101080;
        D_00222B14.colors[3] = 0x80101080;
        func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
        draw_square(&to, vu0_const_x(0x3E19999A), 0.0f);
    }
}

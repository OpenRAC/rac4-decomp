/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 w0;
    s32 w4;
    u8 pad8[0x1C];
    f32 f24;
    f32 f28;
    f32 f2C;
    u8 b30, b31, b32, pad33, b34, b35, b36;
    u8 pad37[0x15];
    f32 f4C;
    u8 pad50[0x14];
    s8 c64[6];
} WaterSurface;

#define C0(T, o) (*(T *)(D_00223678 + (o)))

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    s64 value;
    s32 reg;
    s32 padC;
} Setting;

extern u8 D_0021DEB9;
extern s32 game_frame_count;
typedef struct {
    Vec pos;
    u8 pad10[0x10];
    Vec m[4];
} Camera;
extern Camera D_0022CE40;
typedef struct {
    u8 pad0[0xB0];
    f32 fB0, fB4;
    u8 padB8[0xD8];
    vu0_q f190, f1A0;
    u8 pad1B0[0x20];
    f32 f1D0, f1D4;
} View;
extern View D_0023CAC0;
extern s32 D_0023CB70[];
extern s32 D_0023CB74[];
f32 D_00220AF8 = 1.0f;
extern f32 D_00223670;
extern f32 D_00223694;
extern f32 D_0022368C;
extern f32 D_00223698;
extern f32 D_0022369C;
extern f32 D_002236A0;
extern f32 D_002236A4;
extern s32 D_00222718__pal;
extern u32 *D_00223310[1];
extern u8 *D_00223678;
extern s32 D_0022367C;
extern s32 D_00223680;
extern s32 D_00223684;
extern s32 D_00223688;
extern u16 D_00116200[];
extern u8 D_00116210[];
extern u8 D_00222690[8];
extern u8 D_0038CFB0[];

extern f32 func_00454208(f32, f32);
extern void func_L02_003C67A8(vu0_q *, vu0_q *, vu0_q *, f32);
extern void func_L02_003C6730(vu0_q *, const vu0_q *, const vu0_q *, const vu0_q *, const vu0_q *);
extern void func_004E87A0(s32, s32);
extern u64 func_004495D8(s32, s32);
extern void func_0044E528(void *, s32, s64, s32);
extern s32 gs_state_cache_update(void *, s32, s64);
extern void func_L02_003C6488(void *, void *, void *, f32);
extern f32 angle_wrap_pi(f32);
extern f32 func_L02_003C5BF0(f32);

static __inline__ void scale_by(vu0_q *v, vu0_q s) {
    *v = vu0_scale_xyz(*v, s);
}

static __inline__ void put_x(vu0_q *v, vu0_q x) {
    *v = vu0_set_x(*v, x);
}

static __inline__ void put_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

static __inline__ void flip(vu0_q *m) {
    m[1] = vu0_scale_xyz(m[1], vu0_const_x(0xBF800000));
}

static __inline__ f32 distance(vu0_q b, vu0_q a, vu0_q *saved) {
    vu0_q ones, product, sum;
    vu0_q d = vu0_sub_xyz(a, b);
    ones = vu0_ones();
    product = vu0_square(d);
    sum = vu0_sum_lo_xyz(product, ones);
    sum = vu0_sqrt_slot_x(sum, &saved[0]);
    saved[1] = sum;
    return vu0_read_x(sum);
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *in) {
    *out = *in;
}

static __inline__ vu0_q turned_right(s32 x, f32 y) {
    return vu0_pair_mixed(x, y);
}

static __inline__ vu0_q turned_left(f32 x, s32 y) {
    return vu0_pair_mixed(x, y);
}

static __inline__ vu0_q xy_of(const s32 *x, f32 y) {
    return vu0_load_pair(*x, y);
}

/* Turns *v by the matrix m, in place, and returns the turned point, which is also left in *turned. */
static __inline__ vu0_q turn_point(vu0_q *v, const vu0_q *m, vu0_q *turned) {
    *turned = vu0_turn4(*v, m);
    *v = *turned;
    return *turned;
}

/* Draws the visible stretch of a water surface: finds it from the camera, then queues its materials, waves and matrices.
 * dir and up are read before they are set, as on the disc: their lanes are written one by one. */
void water_surface_draw(u8 *moby) {
    vu0_q m[3];
    union { vu0_q q[2]; f32 f[2]; } saved;
    Vec v50, v30, v110, v60, v70, vD0, v90, vB0;
    vu0_q vE0;
    u64 a, b;
    WaterSurface *surface;
    f32 cur, time, ang, n0, n1, inv, d, ox, nx, q, u1, t, lim;
    f32 s0, c0;
    s32 vf15;
    s32 ok, i;
    u32 k;
    Camera *cam;
    Vec *rows;
    vu0_q *mtx;
    View *late;
    vu0_q minus, v100, dir, up, side;

    surface = *(WaterSurface **)(moby + 0xAC);
    if (D_0021DEB9) {
        flip(&D_0022CE40.m[0].q);
    }
    cur = surface->f4C;
    cam = &D_0022CE40;
    time = (f32)game_frame_count * 0.020000001f;
    lim = vu0_lane_z(cam->pos.q);
    ok = lim <= cur + 0.5f;
    if ((u8)ok) {
        cur = lim - 0.5f;
    }
    rows = cam->m;
    ang = func_00454208(cam->m[2].f[2], cam->m[1].f[2]);
    n1 = cam->m[0].f[0];
    n0 = -cam->m[0].f[1];
    inv = 1.0f / sqrt_asm(n1 * n1 + n0 * n0);
    n1 = n1 * inv;
    n0 = n0 * inv;
    vu0_transpose3(m, &rows->q);
    ang = ang * 1.2732395f;
    ang = ang + 8.0f;
    put_x(&dir, vu0_const_x(0x3F800000));
    k = (s32)ang & 7;
    put_w(&dir, vu0_w_bits(0));
    switch (k) {
    case 0:
    case 1:
        dir = vu0_set_y(dir, vu0_float_x(-D_0023CAC0.fB0));
        dir = vu0_set_z(dir, vu0_float_x(-D_0023CAC0.fB4));
        break;
    case 2:
    case 3:
        dir = vu0_set_y(dir, vu0_float_x(-D_0023CAC0.fB0));
        dir = vu0_set_z(dir, vu0_load_x(D_0023CAC0.fB4));
        break;
    case 4:
    case 5:
        dir = vu0_set_y(dir, vu0_load_x(D_0023CAC0.fB0));
        dir = vu0_set_z(dir, vu0_load_x(D_0023CAC0.fB4));
        break;
    case 6:
    case 7:
        dir = vu0_set_y(dir, vu0_load_x(D_0023CAC0.fB0));
        dir = vu0_set_z(dir, vu0_float_x(-D_0023CAC0.fB4));
        break;
    }
    v30.q = vu0_turn(dir, &D_0022CE40.m[0].q);
    if (0.0f <= vec_z(v30.q)) {
        return;
    }
    side = vu0_turn(vu0_set_z(v30.q, vu0_const_x(0)), m);
    if (vec_x(side) >= 0.0f) {
        cur += D_00223694;
    } else {
        cur -= D_00223694;
    }
    func_L02_003C67A8(&v50.q, &D_0022CE40.pos.q, &v30.q, cur);
    put_w(&up, vu0_w_bits(0));
    switch (k) {
    case 0:
    case 3:
        up = vu0_set_xyz(up, pcpyld_asm(vu0_pair_const_q(0, 0), xy_of(D_0023CB70, -1.0f)));
        break;
    case 1:
    case 6:
        up = vu0_set_xyz(up, pcpyld_asm(vu0_pair_const_q(0xBF800000, 0), xy_of(D_0023CB74, 0)));
        break;
    case 2:
    case 5:
        up = vu0_set_xyz(up, pcpyld_asm(vu0_pair_const_q(0x3F800000, 0), xy_of(D_0023CB74, 0)));
        break;
    case 4:
    case 7:
        up = vu0_set_xyz(up, pcpyld_asm(vu0_pair_const_q(0, 0), xy_of(D_0023CB70, 1.0f)));
        break;
    }
    v70.q = vu0_turn(up, &D_0022CE40.m[0].q);
    v110.q = vu0_pack(vu0_pair_floats(n0, n1), vu0_pair_const(0, 0));
    func_L02_003C6730(&v60.q, &v50.q, &v110.q, &D_0022CE40.pos.q, &v70.q);
    d = distance(v60.q, v50.q, saved.q);
    vD0.q = vu0_add_xyz(v50.q, v60.q);
    vD0.q = vu0_scale_xyz(vD0.q, vu0_const_x(0x3F000000));
    {
        vu0_q rel = vu0_sub_xyz(vD0.q, D_0022CE40.pos.q);
        f32 back = -n0;

        v100 = rel;
        v100 = vu0_turn_self(v100, m);
        ox = vec_x(v100);
        v100 = rel;
        v100 = vu0_add_x(v100, vu0_float_x(n1 * 650.0f));
        v100 = vu0_add_y(v100, vu0_float_x(back * 650.0f));
        v100 = vu0_turn_self(v100, m);
        nx = vec_x(v100);
    }
    q = d * nx / ox;
    if (d < 32.0f) {
        d = 32.0f;
    }
    D_00223670 = (q - d) * D_00220AF8 / ((nx - ox) * d);
    if (vec_x(side) >= 0.0f) {
        vD0.q = vu0_sub_z(vD0.q, vu0_load_x(D_00223694));
    } else {
        vD0.q = vu0_add_z(vD0.q, vu0_load_x(D_00223694));
    }
    v90.q = vu0_scale_xyz(v110.q, vu0_float_x(d * 0.015625f));
    switch (k) {
    case 0:
    case 7: {
        const Vec *axes = D_0022CE40.m;

        vB0.q = pcpyld_asm(vu0_pair_const_q(0, 0), turned_right(*(s32 *)&axes[1].f[1], -axes[1].f[0]));
        break;
    }
    case 1:
    case 2: {
        const Vec *axes = D_0022CE40.m;

        vB0.q = pcpyld_asm(vu0_pair_const_q(0, 0), turned_left(-axes[2].f[1], *(s32 *)&axes[2].f[0]));
        break;
    }
    case 3:
    case 4: {
        const Vec *axes = D_0022CE40.m;

        vB0.q = pcpyld_asm(vu0_pair_const_q(0, 0), turned_left(-axes[1].f[1], *(s32 *)&axes[1].f[0]));
        break;
    }
    case 5:
    case 6: {
        const Vec *axes = D_0022CE40.m;

        vB0.q = pcpyld_asm(vu0_pair_const_q(0, 0), turned_right(*(s32 *)&axes[2].f[1], -axes[2].f[0]));
        break;
    }
    }
    {
        vu0_q sq = vu0_mul_xyz(vB0.q, vB0.q);

        inv = 1.0f / sqrt_asm(vec_x(sq) + vec_y(sq));
    }
    {
        vu0_q eye = D_0022CE40.pos.q;

        vE0 = vu0_sub_xyz(vD0.q, eye);
        vE0 = vu0_set_w_one(vE0);
    }
    {
        vu0_q s6, s4, s3;
        vu0_q unit = vu0_const_x(0x44800000);
        v100 = vE0;
        scale_by(&v100, unit);
        s6 = turn_point(&v100, (vu0_q *)&D_0022CE40 - 4, saved.q);
        vB0.q = vu0_scale_xyz(vB0.q, vu0_float_x(inv * D_00220AF8));
        v100 = v90.q;
        scale_by(&v100, unit);
        s4 = turn_point(&v100, (vu0_q *)&D_0022CE40 - 4, saved.q);
        v100 = vB0.q;
        scale_by(&v100, unit);
        s3 = turn_point(&v100, (vu0_q *)&D_0022CE40 - 4, saved.q);

        if (D_00222718__pal != 10) {
            func_004E87A0((s32)D_00116210, D_00116200[0]);
            D_00222718__pal = 10;
        }
        D_00223310[0][0] = D_0022367C | 0x30000000;
        a = 0;
        b = 0;
        D_00223310[0][1] = (u32)D_0038CFB0;
        D_00223310[0][2] = 0x13000000;
        D_00223310[0][3] = D_0022367C | 0x50000000;
        D_00223310[0] += 4;
        if (surface->w0 >= 0) {
            a = func_004495D8(surface->w0 + 0x62, 1);
            if (D_00223680 > 0) {
                u64 lo = D_00223684;
                u64 hi = D_00223688;
                lo |= func_004495D8(surface->c64[0] + 0x62, 1) & 0x3FFF;
                if (D_00223680 > 1) {
                    lo |= (func_004495D8(surface->c64[1] + 0x62, 1) & 0x3FFF) << 20;
                    if (D_00223680 > 2) {
                        lo |= (func_004495D8(surface->c64[2] + 0x62, 1) & 0x3FFF) << 40;
                        if (D_00223680 > 3) {
                            hi |= func_004495D8(surface->c64[3] + 0x62, 1) & 0x3FFF;
                            if (D_00223680 > 4) {
                                hi |= (func_004495D8(surface->c64[4] + 0x62, 1) & 0x3FFF) << 20;
                                if (D_00223680 > 5) {
                                    hi |= (func_004495D8(surface->c64[5] + 0x62, 1) & 0x3FFF) << 40;
                                }
                            }
                            func_0044E528(D_00222690, 0x36, hi, 0);
                        }
                    }
                }
                func_0044E528(D_00222690, 0x34, lo, 0);
            }
        }
        if (surface->w4 >= 0) {
            b = func_004495D8(surface->w4 + 0x62, 1);
        }
        D_00223310[0][0] = 0x1000002B;
        D_00223310[0][1] = 0;
        D_00223310[0][2] = 0x1000404;
        D_00223310[0][3] = 0x6C2B0000;
        {
            u32 *w = D_00223310[0];
            D_00223678 = (u8 *)(w + 4);
            D_00223310[0] = w + 0xB0;
            w[0xB0] = 0x10000000;
        }
        D_00223310[0][1] = 0;
        D_00223310[0][2] = 0x14000000;
        D_00223310[0][3] = 0x11000000;
        D_00223310[0] += 4;
        func_L02_003C6488(&vD0.q, &v90.q, &vB0.q, time);
        C0(f32, 0x160) = surface->b30;
        C0(f32, 0x164) = surface->b31;
        C0(f32, 0x168) = surface->b32;
        C0(f32, 0x16C) = 0.0f;
        C0(vu0_q, 0x100) = s6;
        C0(vu0_q, 0x110) = s4;
        C0(vu0_q, 0x120) = s3;
    }
    u1 = 1.0f / surface->f24;
    t = surface->f28 * 0.017453292f;
    vu0_lanes_xy(vu0_c60_free_acc(angle_wrap_pi(t), vf15), saved.f);
    s0 = surface->f2C * saved.f[0];
    c0 = surface->f2C * saved.f[1];
    C0(f32, 0x130) = func_L02_003C5BF0((-vu0_lane_y(vD0.q) + time * s0) * u1);
    C0(f32, 0x134) = func_L02_003C5BF0((vD0.f[0] - time * c0) * u1);
    C0(f32, 0x138) = 1.0f;
    minus = vu0_const_x(0xBF800000);
    vE0 = vu0_scale_xyz(vE0, minus);
    C0(f32, 0x140) = -vu0_lane_y(v90.q) * u1;
    C0(f32, 0x144) = vu0_lane_x(v90.q) * u1;
    C0(f32, 0x150) = -vu0_lane_y(vB0.q) * u1;
    C0(f32, 0x154) = vu0_lane_x(vB0.q) * u1;
    C0(f32, 0x118) = D_00223670;
    C0(f32, 0x13C) = 0.0f;
    C0(f32, 0x15C) = 1.0f;
    mtx = (vu0_q *)&D_0022CE40 - 4;
    C0(vu0_q, 0x180) = vu0_scale(mtx[2], vu0_const_x(0x44800000));
    set_vec(&C0(vu0_q, 0x190), &D_0023CAC0.f190);
    late = &D_0023CAC0;
    C0(f32, 0x190) *= late->f1D0;
    C0(f32, 0x194) *= late->f1D4;
    C0(vu0_q, 0x1A0) = late->f1A0;
    C0(s32, 0x1B0) = 0x21;
    C0(s32, 0x1B4) = 0x32;
    C0(s32, 0x1B8) = 0x32;
    C0(s32, 0x1BC) = 5;
    C0(f32, 0x268) = D_00223698;
    C0(f32, 0x26C) = D_0022369C;
    C0(f32, 0x19C) = D_002236A0;
    C0(f32, 0x1AC) = D_002236A4;
    C0(s32, 0x1C0) = 0x8000;
    C0(s32, 0x1C4) = surface->w0 >= 0 ? 0x303E4000 : 0x30364000;
    C0(s32, 0x1C8) = 0x412;
    C0(s32, 0x1CC) = 0;
    C0(vu0_q, 0x210) = vE0;
    C0(vu0_q, 0x220) = vu0_scale_xyz(v90.q, minus);
    C0(vu0_q, 0x230) = vu0_scale_xyz(vB0.q, minus);
    C0(f32, 0x22C) = n1 * D_0022368C;
    C0(f32, 0x21C) = -n0 * D_0022368C;
    C0(f32, 0x228) = 1.0f;
    C0(s32, 0x240) = surface->b34;
    C0(s32, 0x244) = surface->b35;
    C0(s32, 0x248) = surface->b36;
    C0(s32, 0x250) = 0x8000;
    C0(s32, 0x254) = surface->w4 >= 0 ? 0x313E4000 : 0x31364000;
    C0(s32, 0x258) = 0x412;
    C0(s32, 0x25C) = 0;
    switch (k) {
    case 0:
    case 7:
        C0(s32, 0x270) = 0x32;
        C0(s32, 0x274) = 0x31;
        C0(s32, 0x278) = 8;
        break;
    case 1:
    case 2:
        C0(s32, 0x270) = 0x34;
        C0(s32, 0x274) = 0x38;
        C0(s32, 0x278) = 2;
        break;
    case 3:
    case 4:
        C0(s32, 0x270) = 0x31;
        C0(s32, 0x274) = 0x32;
        C0(s32, 0x278) = 4;
        break;
    case 5:
    case 6:
        C0(s32, 0x270) = 0x38;
        C0(s32, 0x274) = 0x34;
        C0(s32, 0x278) = 1;
        break;
    }
    if (D_0021DEB9) {
        s32 x = C0(s32, 0x274);
        s32 y = C0(s32, 0x270);
        C0(s32, 0x270) = x;
        C0(s32, 0x274) = y;
    }
    C0(s32, 0x280) = 1;
    C0(s32, 0x284) = 0x10000000;
    C0(s32, 0x288) = 0xE;
    C0(s32, 0x28C) = 0;
    C0(u64, 0x290) = a;
    C0(s32, 0x298) = 6;
    C0(u64, 0x2A0) = b;
    C0(s32, 0x2A8) = 7;
    if (D_0021DEB9) {
        flip(&D_0022CE40.m[0].q);
    }
    for (i = 1; i < D_0022367C; i++) {
        gs_state_cache_update(D_00222690, ((Setting *)D_0038CFB0)[i].reg, ((Setting *)D_0038CFB0)[i].value);
    }
    gs_state_cache_update(D_00222690, 6, a);
}

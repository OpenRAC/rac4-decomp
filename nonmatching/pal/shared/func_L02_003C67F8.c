/* cflags: @divpad -mvu0-use-vf0-vf9 */
/* PAL near miss. SIZE ours 4304 / disc 4328.
 * Check: python3 tools/check_func.py --version pal func_L02_003C67F8 nonmatching/pal/shared/func_L02_003C67F8.c --diff */
#include "common.h"
#include "vu0.h"

/* The water that an object stands for. */
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x24 - 8];
    f32 f24;
    f32 f28;
    f32 f2C;
    u8 f30;
    u8 f31;
    u8 f32_;
    u8 pad33;
    u8 f34;
    u8 f35;
    u8 f36;
    u8 pad37[0x4C - 0x37];
    f32 f4C;
    u8 pad50[0x64 - 0x50];
    s8 f64_[6];
} Water;

typedef struct {
    u8 pad0[0xAC];
    Water *fAC;
} Moby;

typedef struct {
    u8 pad0[0xB0];
    f32 fB0;
    f32 fB4;
    u8 padB8[0x190 - 0xB8];
    vu0_q f190;
    vu0_q f1A0;
    u8 pad1B0[0x1D0 - 0x1B0];
    f32 f1D0;
    f32 f1D4;
} View;

/* A register of the GS and its value. */
typedef struct {
    u64 f0;
    s32 f8;
    s32 fC;
} Setting;

extern u8 D_0021DEB9;
extern s32 D_0021DE40;
extern s32 D_002213F8__pal;
extern u16 D_00116200[];
extern s32 D_00116210[];
extern u32 *D_00221F20;
extern u8 D_L00_00222350[8];
extern View D_L01_0023FF40;
extern vu0_q D_L02_0022CE00[];
extern f32 D_002373F0[];
extern f32 D_L02_0023CB74[];
f32 D_L02_00220AF8 = 1.0f;
extern f32 D_L02_00223670;
extern f32 *D_L02_00223678;
extern s32 D_L02_0022367C;
extern s32 D_L02_00223680;
extern s32 D_L02_00223684;
extern s32 D_L02_00223688;
extern f32 D_L02_0022368C;
extern f32 D_L02_00223694;
extern f32 D_L02_00223698;
extern f32 D_L02_0022369C;
extern f32 D_L02_002236A0;
extern f32 D_L02_002236A4;
extern Setting D_L02_0038CFB0[];

extern u64 func_004495D8(s32, s32);
extern void func_0044E528(void *, s32, u64, s32);
extern s32 func_0044E5B0(void *, u32, s64);
extern f32 func_00454208(f32, f32);
extern void func_004E87A0(s32, s32);
extern f32 func_L02_003C5B40(f32);
extern f32 func_L02_003C5BF0(f32);
extern void func_L02_003C6488(vu0_q *, vu0_q *, vu0_q *, f32);
extern void func_L02_003C6730(vu0_q *, const vu0_q *, const vu0_q *, const vu0_q *, const vu0_q *);
extern void func_L02_003C67A8(vu0_q *, vu0_q *, vu0_q *, f32);

#define vu0_turn_self_acc(v, x, y, z, acc) __extension__({ vu0_q r_ = v; \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(r_));                \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(r_));     \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(r_));     \
        __asm__("vmaddw.xyzw %0, $vf0, %0w" : "+j"(r_) : "l"(acc)); r_; })
#define SCREEN (&D_L02_0022CE00[0])
#define CAMERA (&D_L02_0022CE00[4])
#define AXES (&D_L02_0022CE00[6])

/* Mirrors the second axis of the camera. */
static __inline__ void mirror(vu0_q *axes) {
    axes[1] = vu0_scale_xyz(axes[1], vu0_const_x(0xBF800000));
}

/* Whether a height is at most half a unit above another. */
static __inline__ s32 is_near(f32 z, f32 height) {
    s32 near = z <= height + 0.5f;

    return (u8)near;
}

/* A vector of its two halves. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* A number in memory and a constant, side by side. */
static __inline__ vu0_q lanes_at(const f32 *x, f32 y) {
    return vu0_load_pair(*x, y);
}

/* An axis of a matrix turned by a quarter to the right, or to the left, and made level. */
static __inline__ vu0_q turned_right(const vu0_q *axes, s32 i) {
    const f32 *axis = (const f32 *)&axes[i];

    return join(vu0_pair_mixed(axis[1], -axis[0]), vu0_pair_const_q(0, 0));
}

static __inline__ vu0_q turned_left(const vu0_q *axes, s32 i) {
    const f32 *axis = (const f32 *)&axes[i];

    return join(vu0_pair_mixed(-axis[1], axis[0]), vu0_pair_const_q(0, 0));
}

/* The distance between two places. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q to = *b;
    vu0_q ones = vu0_ones();
    vu0_q way = vu0_sub_xyz(*a, to);

    return vu0_read_x(vu0_sqrt(vu0_sum_scheduled_xyz(vu0_square(way), ones), saved));
}

/* Sets a level vector. */
static __inline__ void set_level(vu0_q *v, f32 x, f32 y) {
    *v = join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0));
}

/* A vector on its way to a general register. */
static __inline__ vu0_q kept(vu0_q v) {
    vu0_q saved[1];

    saved[0] = v;
    return vu0_to_quad(v);
}

/* Where the flow has carried the pattern of the water, as seen from a place. */
static __inline__ void set_flow(f32 angle, f32 speed, const vu0_q *from, f32 time, f32 rate) {
    f32 pair[2];
    s32 vf15;
    f32 x, y;

    vu0_sin_cos(func_L02_003C5B40(angle), pair, vf15);
    x = speed * pair[0];
    y = speed * pair[1];
    D_L02_00223678[0x4C] = func_L02_003C5BF0((-vu0_lane_y(*from) + time * x) * rate);
    D_L02_00223678[0x4D] = func_L02_003C5BF0((vu0_lane_x(*from) - time * y) * rate);
}

/* Draws the water of an object: finds the part of its surface that the camera sees, and hands its waves, colours and
 * textures to the vector unit. */
void func_L02_003C67F8(Moby *moby) {
    vu0_q rows[3];
    vu0_q start;
    vu0_q ray;
    vu0_q side;
    vu0_q hit;
    vu0_q normal;
    vu0_q centre;
    vu0_q across;
    vu0_q along;
    vu0_q place;
    u64 colour;
    u64 detail;
    vu0_q edge;
    vu0_q corner;
    vu0_q lanes;
    vu0_q spot, turned;
    vu0_q *axes;
    vu0_q base;
    vu0_q level_base;
    vu0_q minus;
    vu0_q screen_centre, screen_across, screen_along;
    Water *water = moby->fAC;
    f32 *camera;
    f32 height;
    f32 time;
    f32 side_x, side_y;
    f32 inverse;
    f32 length;
    f32 near_x, far_x;
    f32 rate, ratio;
    s32 sector;
    s32 acc;
    s32 i;

    if (D_0021DEB9) {
        mirror(AXES);
    }
    height = water->f4C;
    camera = (f32 *)CAMERA;
    time = D_0021DE40 * 0.020000001f;
    if (is_near(camera[2], height)) {
        height = camera[2] - 0.5f;
    }
    axes = &CAMERA[2];
    sector = (s32)(func_00454208(camera[18], camera[14]) * 1.2732395f + 8.0f) & 7;
    side_y = -camera[9];
    side_x = camera[8];
    inverse = 1.0f / sqrt_asm(side_x * side_x + side_y * side_y);
    side_y *= inverse;
    side_x *= inverse;
    vu0_transpose3(rows, axes);
    edge = vu0_set_x(edge, vu0_const_x(0x3F800000));
    base = vu0_set_w(edge, vu0_w_bits(0));
    edge = base;
    switch (sector) {
    case 0:
    case 1:
        edge = vu0_set_y(base, vu0_float_x(-D_L01_0023FF40.fB0));
        edge = vu0_set_z(edge, vu0_float_x(-D_L01_0023FF40.fB4));
        break;
    case 2:
    case 3:
        edge = vu0_set_y(base, vu0_float_x(-D_L01_0023FF40.fB0));
        edge = vu0_set_z(edge, vu0_load_x(D_L01_0023FF40.fB4));
        break;
    case 4:
    case 5:
        edge = vu0_set_y(base, vu0_load_x(D_L01_0023FF40.fB0));
        edge = vu0_set_z(edge, vu0_load_x(D_L01_0023FF40.fB4));
        break;
    case 6:
    case 7:
        edge = vu0_set_y(base, vu0_load_x(D_L01_0023FF40.fB0));
        edge = vu0_set_z(edge, vu0_float_x(-D_L01_0023FF40.fB4));
        break;
    }
    ray = vu0_turn(edge, AXES);
    if (vec_z(ray) >= 0.0f) {
        return;
    }
    lanes = vu0_turn(vu0_set_z(ray, vu0_const_x(0)), rows);
    if (vec_x(lanes) >= 0.0f) {
        height += D_L02_00223694;
    } else {
        height -= D_L02_00223694;
    }
    func_L02_003C67A8(&start, CAMERA, &ray, height);
    level_base = vu0_set_w(corner, vu0_w_bits(0));
    corner = level_base;
    switch (sector) {
    case 0:
    case 3:
        corner = vu0_set_xyz(level_base, join(lanes_at(D_002373F0, -1.0f), vu0_pair_const_q(0, 0)));
        break;
    case 1:
    case 6:
        corner = vu0_set_xyz(level_base, join(lanes_at(D_L02_0023CB74, 0.0f), vu0_pair_const_q(0xBF800000, 0)));
        break;
    case 2:
    case 5:
        corner = vu0_set_xyz(level_base, join(lanes_at(D_L02_0023CB74, 0.0f), vu0_pair_const_q(0x3F800000, 0)));
        break;
    case 4:
    case 7:
        corner = vu0_set_xyz(level_base, join(lanes_at(D_002373F0, 1.0f), vu0_pair_const_q(0, 0)));
        break;
    }
    normal = vu0_turn(corner, AXES);
    set_level(&side, side_y, side_x);
    func_L02_003C6730(&hit, &start, &side, CAMERA, &normal);
    length = distance(&start, &hit);
    centre = vu0_add_xyz(start, hit);
    centre = vu0_scale_xyz(centre, vu0_const_x(0x3F000000));
    spot = vu0_sub_xyz(centre, CAMERA[0]);
    turned = spot;
    turned = vu0_turn_self_acc(turned, rows[0], rows[1], rows[2], acc);
    near_x = vu0_read_x(turned);
    turned = vu0_add_x(spot, vu0_float_x(side_x * 650.0f));
    turned = vu0_add_y(turned, vu0_float_x(-side_y * 650.0f));
    turned = vu0_turn_self_acc(turned, rows[0], rows[1], rows[2], acc);
    far_x = vu0_read_x(turned);
    ratio = length * far_x / near_x;
    if (length < 32.0f) {
        length = 32.0f;
    }
    D_L02_00223670 = (ratio - length) * D_L02_00220AF8 / ((far_x - near_x) * length);
    if (vec_x(lanes) >= 0.0f) {
        centre = vu0_sub_z(centre, vu0_load_x(D_L02_00223694));
    } else {
        centre = vu0_add_z(centre, vu0_load_x(D_L02_00223694));
    }
    across = vu0_scale_xyz(side, vu0_float_x(length * 0.015625f));
    switch (sector) {
    case 0:
    case 7:
        along = turned_right(AXES, 1);
        break;
    case 1:
    case 2:
        along = turned_left(AXES, 2);
        break;
    case 3:
    case 4:
        along = turned_left(AXES, 1);
        break;
    case 5:
    case 6:
        along = turned_right(AXES, 2);
        break;
    }
    place = centre;
    place = vu0_sub_xyz(place, CAMERA[0]);
    place = vu0_set_w_one(place);
    {
        vu0_q squares = vu0_mul_xyz(along, along);

        f32 part = 1.0f / sqrt_asm(vec_x(squares) + vec_y(squares));

        along = vu0_scale_xyz(along, vu0_float_x(part * D_L02_00220AF8));
    }
    {
        vu0_q v, unit;

        unit = vu0_const_x(0x44800000);
        v = vu0_scale_xyz(place, unit);
        screen_centre = kept(vu0_turn4_row(v, SCREEN[0], SCREEN[1], SCREEN[2], SCREEN[3], acc));
        v = vu0_scale_xyz(across, unit);
        screen_across = kept(vu0_turn4_row(v, SCREEN[0], SCREEN[1], SCREEN[2], SCREEN[3], acc));
        v = vu0_scale_xyz(along, unit);
        screen_along = kept(vu0_turn4_row(v, SCREEN[0], SCREEN[1], SCREEN[2], SCREEN[3], acc));
    }
    if (D_002213F8__pal != 10) {
        func_004E87A0((s32)D_00116210, D_00116200[0]);
        D_002213F8__pal = 10;
    }
    colour = 0;
    detail = 0;
    D_00221F20[0] = D_L02_0022367C | 0x30000000;
    D_00221F20[1] = (u32)D_L02_0038CFB0;
    D_00221F20[2] = 0x13000000;
    D_00221F20[3] = D_L02_0022367C | 0x50000000;
    D_00221F20 += 4;
    if (*(s32 *)water >= 0) {
        colour = func_004495D8(water->f0 + 98, 1);
        if (D_L02_00223680 > 0) {
            u64 first = D_L02_00223684;
            u64 second = D_L02_00223688;

            first |= func_004495D8(water->f64_[0] + 98, 1) & 0x3FFF;
            if (D_L02_00223680 > 1) {
                first |= (func_004495D8(water->f64_[1] + 98, 1) & 0x3FFF) << 20;
                if (D_L02_00223680 > 2) {
                    first |= (func_004495D8(water->f64_[2] + 98, 1) & 0x3FFF) << 40;
                    if (D_L02_00223680 > 3) {
                        second |= func_004495D8(water->f64_[3] + 98, 1) & 0x3FFF;
                        if (D_L02_00223680 > 4) {
                            second |= (func_004495D8(water->f64_[4] + 98, 1) & 0x3FFF) << 20;
                            if (D_L02_00223680 > 5) {
                                second |= (func_004495D8(water->f64_[5] + 98, 1) & 0x3FFF) << 40;
                            }
                        }
                        func_0044E528(D_L00_00222350, 0x36, second, 0);
                    }
                }
            }
            func_0044E528(D_L00_00222350, 0x34, first, 0);
        }
    }
    if (water->f4 >= 0) {
        detail = func_004495D8(water->f4 + 98, 1);
    }
    D_00221F20[0] = 0x1000002B;
    D_00221F20[1] = 0;
    D_00221F20[2] = 0x01000404;
    D_00221F20[3] = 0x6C2B0000;
    D_00221F20 += 4;
    D_L02_00223678 = (f32 *)D_00221F20;
    D_00221F20 += 0xAC;
    D_00221F20[0] = 0x10000000;
    D_00221F20[1] = 0;
    D_00221F20[2] = 0x14000000;
    D_00221F20[3] = 0x11000000;
    D_00221F20 += 4;
    func_L02_003C6488(&centre, &across, &along, time);
    D_L02_00223678[0x58] = water->f30;
    D_L02_00223678[0x59] = water->f31;
    D_L02_00223678[0x5A] = water->f32_;
    ((s32 *)D_L02_00223678)[0x5B] = 0;
    ((vu0_q *)D_L02_00223678)[0x10] = screen_centre;
    ((vu0_q *)D_L02_00223678)[0x11] = screen_across;
    ((vu0_q *)D_L02_00223678)[0x12] = screen_along;
    rate = 1.0f / water->f24;
    set_flow(water->f28 * 0.017453292f, water->f2C, &centre, time, rate);
    D_L02_00223678[0x4E] = 1.0f;
    minus = vu0_const_x(0xBF800000);
    place = vu0_scale_xyz(place, minus);
    D_L02_00223678[0x50] = -vu0_lane_y(across) * rate;
    D_L02_00223678[0x51] = vu0_lane_x(across) * rate;
    D_L02_00223678[0x54] = -vu0_lane_y(along) * rate;
    D_L02_00223678[0x55] = vu0_lane_x(along) * rate;
    D_L02_00223678[0x46] = D_L02_00223670;
    ((s32 *)D_L02_00223678)[0x4F] = 0;
    D_L02_00223678[0x57] = 1.0f;
    ((vu0_q *)D_L02_00223678)[0x18] = vu0_scale(D_L02_0022CE00[2], vu0_const_x(0x44800000));
    ((vu0_q *)D_L02_00223678)[0x19] = D_L01_0023FF40.f190;
    D_L02_00223678[0x64] *= D_L01_0023FF40.f1D0;
    D_L02_00223678[0x65] *= D_L01_0023FF40.f1D4;
    ((vu0_q *)D_L02_00223678)[0x1A] = D_L01_0023FF40.f1A0;
    ((s32 *)D_L02_00223678)[0x6C] = 0x21;
    ((s32 *)D_L02_00223678)[0x6D] = 0x32;
    ((s32 *)D_L02_00223678)[0x6E] = 0x32;
    ((s32 *)D_L02_00223678)[0x6F] = 5;
    D_L02_00223678[0x9A] = D_L02_00223698;
    D_L02_00223678[0x9B] = D_L02_0022369C;
    D_L02_00223678[0x67] = D_L02_002236A0;
    D_L02_00223678[0x6B] = D_L02_002236A4;
    ((s32 *)D_L02_00223678)[0x70] = 0x8000;
    ((s32 *)D_L02_00223678)[0x71] = water->f0 >= 0 ? 0x303E4000 : 0x30364000;
    ((s32 *)D_L02_00223678)[0x72] = 0x412;
    ((s32 *)D_L02_00223678)[0x73] = 0;
    ((vu0_q *)D_L02_00223678)[0x21] = place;
    ((vu0_q *)D_L02_00223678)[0x22] = vu0_scale_xyz(across, minus);
    ((vu0_q *)D_L02_00223678)[0x23] = vu0_scale_xyz(along, minus);
    D_L02_00223678[0x8B] = side_x * D_L02_0022368C;
    D_L02_00223678[0x87] = -side_y * D_L02_0022368C;
    D_L02_00223678[0x8A] = 1.0f;
    ((s32 *)D_L02_00223678)[0x90] = water->f34;
    ((s32 *)D_L02_00223678)[0x91] = water->f35;
    ((s32 *)D_L02_00223678)[0x92] = water->f36;
    ((s32 *)D_L02_00223678)[0x94] = 0x8000;
    ((s32 *)D_L02_00223678)[0x95] = water->f4 >= 0 ? 0x313E4000 : 0x31364000;
    ((s32 *)D_L02_00223678)[0x96] = 0x412;
    ((s32 *)D_L02_00223678)[0x97] = 0;
    switch (sector) {
    case 0:
    case 7:
        ((s32 *)D_L02_00223678)[0x9C] = 0x32;
        ((s32 *)D_L02_00223678)[0x9D] = 0x31;
        ((s32 *)D_L02_00223678)[0x9E] = 8;
        break;
    case 1:
    case 2:
        ((s32 *)D_L02_00223678)[0x9C] = 0x34;
        ((s32 *)D_L02_00223678)[0x9D] = 0x38;
        ((s32 *)D_L02_00223678)[0x9E] = 2;
        break;
    case 3:
    case 4:
        ((s32 *)D_L02_00223678)[0x9C] = 0x31;
        ((s32 *)D_L02_00223678)[0x9D] = 0x32;
        ((s32 *)D_L02_00223678)[0x9E] = 4;
        break;
    case 5:
    case 6:
        ((s32 *)D_L02_00223678)[0x9C] = 0x38;
        ((s32 *)D_L02_00223678)[0x9D] = 0x34;
        ((s32 *)D_L02_00223678)[0x9E] = 1;
        break;
    }
    if (D_0021DEB9) {
        s32 swap = ((s32 *)D_L02_00223678)[0x9C];

        ((s32 *)D_L02_00223678)[0x9C] = ((s32 *)D_L02_00223678)[0x9D];
        ((s32 *)D_L02_00223678)[0x9D] = swap;
    }
    ((s32 *)D_L02_00223678)[0xA0] = 1;
    ((s32 *)D_L02_00223678)[0xA1] = 0x10000000;
    ((s32 *)D_L02_00223678)[0xA2] = 0xE;
    ((s32 *)D_L02_00223678)[0xA3] = 0;
    ((u64 *)D_L02_00223678)[0x52] = colour;
    ((s32 *)D_L02_00223678)[0xA6] = 6;
    ((u64 *)D_L02_00223678)[0x54] = detail;
    ((s32 *)D_L02_00223678)[0xAA] = 7;
    if (D_0021DEB9) {
        mirror(AXES);
    }
    for (i = 1; i < D_L02_0022367C; i++) {
        func_0044E5B0(D_L00_00222350, D_L02_0038CFB0[i].f8, D_L02_0038CFB0[i].f0);
    }
    func_0044E5B0(D_L00_00222350, 6, colour);
}

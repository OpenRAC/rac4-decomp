/* cflags: @divpad -G16 -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    f32 f20[4];
} View;

f32 D_00220BB8 = 1.0f;
f32 D_00220BBC = 0.15f;
f32 D_00220BC0 = 14.0f;
f32 D_00220BC4 = 10.0f;
f32 D_00220BC8 = 15.0f;
f32 D_00220BCC = 8.0f;
f32 D_00220BD0 = 10.0f;
f32 D_00220BD4 = -10.0f;
s32 D_00220BD8 = 2;
s32 D_00220BDC = 4;
f32 D_00220BE0 = 0.1f;
f32 D_00220BE4 = 0.05f;
f32 D_00220BE8 = 0.5f;
s32 D_00220BF0[4] = {0x19, 0x5C, 0x63, 0x5C};
s32 D_00220C00 = 0x605040;
s32 D_00220C04 = 0x30;
s32 D_00220C08 = 0x808080;
s32 D_00220C0C = 0x50;
s32 D_00220C10 = 0x38;
s32 D_00220C14 = 0x60;
f32 D_00220C18 = 0.5f;
s32 D_00220C1C = 0xffffffff;
f32 D_00220C20 = 0;
extern s32 D_0021DDB8;
extern s32 D_0021DE10;
extern vu0_q D_00223900[1];
extern View D_002301C0;
extern vu0_q D_00242360[];
extern u8 *D_00298958[];
extern s32 func_001633D0(void);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00445488(void);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern s32 func_004756A8(s32, s32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern void func_00493040(vu0_q *, f32, s32, s32, f32);
extern u8 *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* The square of a vector's length. */
static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1], sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether a plane is given. */
static __inline__ s32 is_set(vu0_q *plane) {
    return length2(*plane) > 0.01f;
}

/* The two parts of a length at an angle. */
static __inline__ void polar(f32 angle, f32 length, f32 *x, f32 *y) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *x = pair[1] * length;
    *y = pair[0] * length;
}

/* Whether a point lies on the far side of a plane. */
static __inline__ s32 is_behind(vu0_q *plane, vu0_q point) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(*plane, point), vu0_ones(), acc);
    return vu0_lane_w(*plane) < vu0_read_x(saved[0]) * -1024.0f;
}

/* The height of a direction. */
static __inline__ f32 height(vu0_q *v) {
    return vu0_lane_z(*v);
}

/* A vector of three floats. */
static __inline__ void make(vu0_q *v, f32 x, f32 y, f32 z) {
    *v = vu0_join(vu0_quad_xy(x, y), vu0_z_float_q(z));
}

/* Lets rain fall round the point the camera looks at: each drop that hits the ground makes a ripple and splashes. A
 * plane keeps the drops on one side of it. Only x, y and z of offset are set. */
void func_L01_003CEC68(vu0_q plane, f32 amount) {
    f32 heading;
    f32 tilt;
    vu0_q centre, lift;
    s32 has_plane;

    if (D_0021DDB8 == D_00220C1C) {
        return;
    }
    D_00220C1C = D_0021DDB8;
    D_00220C20 += D_00220BB8 + amount * D_00220BBC;
    heading = func_004539F0(vec_x(*(vu0_q *)D_002301C0.f20), vec_y(*(vu0_q *)D_002301C0.f20));
    lift = vu0_scale_xyz(D_00223900[0], vu0_load_x(D_00220BC0));
    tilt = __builtin_fabsf(vu0_lane_z(*(vu0_q *)D_002301C0.f20));
    centre = D_002301C0.f0;
    centre = vu0_add_xyz(centre, lift);
    has_plane = is_set(&plane);
    while (D_00220C20 > 1.0f) {
        vu0_q offset;
        f32 t, near, far, range, cone;
        vu0_q at, none, from, to, point;
        s32 kind, splashes;
        s32 inner, outer;
        s32 i;

        D_00220C20 -= 1.0f;
        range = func_004725D8(0.0f, 1.0f);
        t = func_004756D0(range, range * range, tilt * 0.5f + 0.5f);
        far = 1.0f - t;
        near = 1.1f - t;
        if (tilt > 0.8f) {
            range = far * D_00220BC4;
            cone = 3.1415927f;
        } else if (tilt < 0.3f) {
            range = near * D_00220BC8;
            cone = 0.61086524f;
        } else {
            tilt = (tilt - 0.3f) * 2.0f;
            range = func_004756D0(near, far, tilt);
            range *= func_004756D0(D_00220BC8, D_00220BC4, tilt);
            cone = func_004756D0(0.61086524f, 3.1415927f, tilt * tilt * tilt * tilt);
        }
        {
            f32 x, y;

            polar(func_00453B10(heading, func_004725D8(-cone, cone)), range, &x, &y);
            offset = vu0_set_xyz(offset, vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0)));
        }
        at = vu0_add_xyz(centre, offset);
        none = vu0_xy_const(0, 0);
        from = vu0_add_xyz(at, vu0_join(none, vu0_load_z(D_00220BD0)));
        to = vu0_add_xyz(at, vu0_join(none, vu0_load_z(D_00220BD4)));
        if (has_plane && (u8)is_behind(&plane, at)) {
            continue;
        }
        if (!func_00441088(&from, &to, 0x1002, 0, 0)) {
            continue;
        }
        kind = func_00445488();
        if (kind == 1) {
            switch (D_0021DE10) {
            case 8:
            case 28:
            case 48:
            case 68:
                kind = 0;
                D_00242360[0] = vu0_add_z(D_00242360[0], vu0_load_x(D_00220C18));
                break;
            default:
                continue;
            }
        }
        vu0_normalize(&D_00242360[2]);
        if (height(&D_00242360[2]) < 0.3f) {
            continue;
        }
        point = D_00242360[0];
        splashes = func_00472590(D_00220BD8, D_00220BDC);
        switch (kind) {
        case 0:
        case 4:
        case 13:
            splashes++;
            func_00493040(&point, func_004725D8(0.1f, 0.2f), 0, -1, 5250.0f);
            break;
        }
        if (D_0021DE10 == 5) {
            outer = D_00220C10;
            inner = D_00220C14;
        } else {
            inner = D_00220C0C;
            outer = D_00220C04;
        }
        if (range > D_00220BCC) {
            range = (range - D_00220BCC) / (D_00220BC8 - D_00220BCC);
            range = range < 1.0f ? range : 1.0f;
            range = range > 0.0f ? range : 0.0f;
            range = (1.0f - range) * 0.5f + 0.5f;
            inner = func_004756A8(0, D_00220C0C, range);
            outer = func_004756A8(0, D_00220C04, range);
        }
        inner <<= 24;
        outer <<= 24;
        for (i = 0; i < splashes; i++) {
            f32 angle, speed, x, y;
            vu0_q way, drop, start, slow;

            angle = func_00472690();
            speed = func_004725D8(0.00083333341f, 0.025000002f);
            polar(angle, speed, &x, &y);
            make(&way, x, y, func_004725D8(0.016666668f, 0.041666668f));
            make(&drop, vec_x(way) * 8.0f, vec_x(way) * 8.0f, -func_004725D8(0.0f, 0.1f));
            start = vu0_add_xyz(point, drop);
            if (i < 2) {
                f32 a, b;
                u8 *part;

                slow = vu0_scale_lit(way, 0.75f);
                a = func_004725D8(D_00220BE4 * 0.9f, D_00220BE4 * 1.1f);
                b = func_004725D8(D_00220BE8 * 0.9f, D_00220BE8 * 1.1f);
                part = func_00494FC8(&start, &slow, func_00472590(10, 20), 0, D_00220C08 | inner, D_00220C08, a * 210000.0f,
                                     b * 210000.0f, 10.0f, 0);
                if (part) {
                    part[3] = 0x48;
                    part[2] = D_00298958[0x2E][0];
                }
            } else {
                u8 *part;

                part = func_00494FC8(&start, &way, func_00472590(30, 60), 2, D_00220C00 | outer, D_00220C00,
                                     D_00220BE0 * 210000.0f, func_004725D8(D_00220BE0 * 0.5f, D_00220BE0) * 210000.0f, 10.0f, 0);
                if (part) {
                    part[3] = 0x44;
                    part[2] = D_00298958[D_00220BF0[func_001633D0() & 3]][0];
                }
            }
        }
    }
}

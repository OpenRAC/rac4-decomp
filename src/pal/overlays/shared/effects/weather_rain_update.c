/* cflags: @divpad -G16 -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    f32 f20[4];
} View;

f32 D_L01_00220C68 = 1.0f;
f32 D_L01_00220C6C = 0.18f;
f32 D_L01_00220C70 = 14.0f;
f32 D_L01_00220C74 = 10.0f;
f32 D_L01_00220C78 = 15.0f;
f32 D_L01_00220C7C = 8.0f;
f32 D_L01_00220C80 = 10.0f;
f32 D_L01_00220C84 = -10.0f;
s32 D_L01_00220C88 = 2;
s32 D_L01_00220C8C = 4;
f32 D_L01_00220C90 = 0.1f;
f32 D_L01_00220C94 = 0.05f;
f32 D_L01_00220C98 = 0.5f;
s32 D_L01_00220CA0[4] = {0x19, 0x5C, 0x63, 0x5C};
s32 D_L01_00220CB0 = 0x605040;
s32 D_L01_00220CB4 = 0x30;
s32 D_L01_00220CB8 = 0x808080;
s32 D_L01_00220CBC = 0x50;
s32 D_L01_00220CC0 = 0x38;
s32 D_L01_00220CC4 = 0x60;
f32 D_L01_00220CC8 = 0.5f;
s32 D_L01_00220CCC = 0xffffffff;
f32 D_L01_00220CD0 = 0;
extern s32 game_frame_count;
extern s32 current_level;
extern vu0_q D_L01_00223A00[1];
extern View D_L00_0022CAC0;
extern vu0_q D_00239860[];
extern u8 *D_00298A58[];
extern s32 func_001633D8(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00445AB0(void);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern s32 lerp_int(s32, s32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_00493BD0(vu0_q *, f32, s32, s32, f32);
extern u8 *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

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
void weather_rain_update(vu0_q plane, f32 intensity) {
    f32 heading;
    f32 tilt;
    vu0_q centre, lift;
    s32 has_plane;

    if (game_frame_count == D_L01_00220CCC) {
        return;
    }
    D_L01_00220CCC = game_frame_count;
    D_L01_00220CD0 += D_L01_00220C68 + intensity * D_L01_00220C6C;
    heading = func_00454208(vec_x(*(vu0_q *)D_L00_0022CAC0.f20), vec_y(*(vu0_q *)D_L00_0022CAC0.f20));
    lift = vu0_scale_xyz(D_L01_00223A00[0], vu0_load_x(D_L01_00220C70));
    tilt = __builtin_fabsf(vu0_lane_z(*(vu0_q *)D_L00_0022CAC0.f20));
    centre = D_L00_0022CAC0.f0;
    centre = vu0_add_xyz(centre, lift);
    has_plane = is_set(&plane);
    while (D_L01_00220CD0 > 1.0f) {
        vu0_q offset;
        f32 t, near, far, range, cone;
        vu0_q at, none, from, to, point;
        s32 kind, splashes;
        s32 inner, outer;
        s32 i;

        D_L01_00220CD0 -= 1.0f;
        range = func_00472EB8(0.0f, 1.0f);
        t = func_00475FB0(range, range * range, tilt * 0.5f + 0.5f);
        far = 1.0f - t;
        near = 1.1f - t;
        if (tilt > 0.8f) {
            range = far * D_L01_00220C74;
            cone = 3.1415927f;
        } else if (tilt < 0.3f) {
            range = near * D_L01_00220C78;
            cone = 0.61086524f;
        } else {
            tilt = (tilt - 0.3f) * 2.0f;
            range = func_00475FB0(near, far, tilt);
            range *= func_00475FB0(D_L01_00220C78, D_L01_00220C74, tilt);
            cone = func_00475FB0(0.61086524f, 3.1415927f, tilt * tilt * tilt * tilt);
        }
        {
            f32 x, y;

            polar(func_00454328(heading, func_00472EB8(-cone, cone)), range, &x, &y);
            offset = vu0_set_xyz(offset, vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0)));
        }
        at = vu0_add_xyz(centre, offset);
        none = vu0_xy_const(0, 0);
        from = vu0_add_xyz(at, vu0_join(none, vu0_load_z(D_L01_00220C80)));
        to = vu0_add_xyz(at, vu0_join(none, vu0_load_z(D_L01_00220C84)));
        if (has_plane && (u8)is_behind(&plane, at)) {
            continue;
        }
        if (!coll_test_line(&from, &to, 0x1002, 0, 0)) {
            continue;
        }
        kind = func_00445AB0();
        if (kind == 1) {
            switch (current_level) {
            case 8:
            case 28:
            case 48:
            case 68:
                kind = 0;
                D_00239860[0] = vu0_add_z(D_00239860[0], vu0_load_x(D_L01_00220CC8));
                break;
            default:
                continue;
            }
        }
        vu0_normalize(&D_00239860[2]);
        if (height(&D_00239860[2]) < 0.3f) {
            continue;
        }
        point = D_00239860[0];
        splashes = func_00472E70(D_L01_00220C88, D_L01_00220C8C);
        switch (kind) {
        case 0:
        case 4:
        case 13:
            splashes++;
            func_00493BD0(&point, func_00472EB8(0.1f, 0.2f), 0, -1, 5250.0f);
            break;
        }
        if (current_level == 5) {
            outer = D_L01_00220CC0;
            inner = D_L01_00220CC4;
        } else {
            inner = D_L01_00220CBC;
            outer = D_L01_00220CB4;
        }
        if (range > D_L01_00220C7C) {
            range = (range - D_L01_00220C7C) / (D_L01_00220C78 - D_L01_00220C7C);
            range = range < 1.0f ? range : 1.0f;
            range = range > 0.0f ? range : 0.0f;
            range = (1.0f - range) * 0.5f + 0.5f;
            inner = lerp_int(0, D_L01_00220CBC, range);
            outer = lerp_int(0, D_L01_00220CB4, range);
        }
        inner <<= 24;
        outer <<= 24;
        for (i = 0; i < splashes; i++) {
            f32 angle, speed, x, y;
            vu0_q way, drop, start, slow;

            angle = func_00472F70();
            speed = func_00472EB8(0.001f, 0.030000001f);
            polar(angle, speed, &x, &y);
            make(&way, x, y, func_00472EB8(0.020000001f, 0.050000004f));
            make(&drop, vec_x(way) * 8.0f, vec_x(way) * 8.0f, -func_00472EB8(0.0f, 0.1f));
            start = vu0_add_xyz(point, drop);
            if (i < 2) {
                f32 a, b;
                u8 *part;

                slow = vu0_scale_lit(way, 0.75f);
                a = func_00472EB8(D_L01_00220C94 * 0.9f, D_L01_00220C94 * 1.1f);
                b = func_00472EB8(D_L01_00220C98 * 0.9f, D_L01_00220C98 * 1.1f);
                part = func_00495C00(&start, &slow, (func_00472E70(10, 20) * 5 + 2) / 6, 0, D_L01_00220CB8 | inner, D_L01_00220CB8, a * 210000.0f,
                                     b * 210000.0f, 10.0f, 0);
                if (part) {
                    part[3] = 0x48;
                    part[2] = D_00298A58[0x2E][0];
                }
            } else {
                u8 *part;

                part = func_00495C00(&start, &way, (func_00472E70(30, 60) * 5 + 2) / 6, 2, D_L01_00220CB0 | outer, D_L01_00220CB0,
                                     D_L01_00220C90 * 210000.0f, func_00472EB8(D_L01_00220C90 * 0.5f, D_L01_00220C90) * 210000.0f, 10.0f, 0);
                if (part) {
                    part[3] = 0x44;
                    part[2] = D_00298A58[D_L01_00220CA0[func_001633D8() & 3]][0];
                }
            }
        }
    }
}

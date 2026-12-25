/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad00[0xC];
    f32 fC;
    u8 pad10[0x34 - 0x10];
    s32 f34;
} Rope;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Rope *fAC;
    u8 padB0[0xF8 - 0xB0];
    f32 fF8;
} Target;

typedef struct {
    u8 pad00[0x54];
    u8 f54;
} Info;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q position;
    f32 fB0[4];
    f32 fC0[4];
    u8 pad00D0[0x130 - 0xD0];
    vu0_q f130;
    u8 pad0140[0x150 - 0x140];
    vu0_q f150;
    u8 pad0160[0x2CC - 0x160];
    f32 f2CC;
    u8 pad02D0[0x2FE - 0x2D0];
    s16 f2FE;
    u8 pad0300[0x370 - 0x300];
    s32 f370;
    u8 pad0374[0x640 - 0x374];
    f32 f640;
    u8 pad0644[0x648 - 0x644];
    s32 f648;
    u8 pad064C[0x17A0 - 0x64C];
    f32 f17A0;
    u8 pad17A4[0x1ED4 - 0x17A4];
    Target *f1ED4;
    u8 pad1ED8[0x1EDC - 0x1ED8];
    s16 f1EDC;
    f32 f1EE0;
    f32 f1EE4;
    f32 f1EE8;
    f32 f1EEC;
    f32 f1EF0;
    f32 f1EF4;
    f32 f1EF8;
    s16 f1EFC;
    s16 f1EFE;
    u8 pad1F00[0x1F04 - 0x1F00];
    f32 f1F04;
    f32 f1F08;
    f32 f1F0C;
    u8 pad1F10[0x25C4 - 0x1F10];
    f32 f25C4;
    u8 pad25C8[0x2E08 - 0x25C8];
    f32 f2E08;
    u8 pad2E0C[0x2EF0 - 0x2E0C];
    Info *f2EF0;
} Hero;

typedef struct {
    f32 value;
} Rate;

extern Rate D_0021DE74;
extern Rate D_0021DE7C;
extern Rate D_0021DE80;
extern f32 func_00454328(f32, f32);
extern f32 func_00454410(f32, f32);
extern f32 func_00454208(f32, f32);
extern f32 func_00476080(f32 *, f32, f32);
extern f32 func_004761C8(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_00476678(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void func_0051C2E8(Hero *, s32, f32);
extern void func_0051CCC0(Hero *, s32, f32, f32, f32);
extern void func_00524030(Hero *, s32, s32, f32, s32);
extern void func_005253B8(Hero *, vu0_q *, vu0_q *, f32);
extern f32 func_00525D80(Hero *, vu0_q *);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void swap_rows(vu0_q *out, vu0_q *in) {
    vu0_q a, b, c, d;

    a = vu0_low_pair(in[1], in[0]);
    b = vu0_low_pair(in[3], in[2]);
    c = vu0_high_pair(in[1], in[0]);
    d = vu0_high_pair(in[3], in[2]);
    out[0] = vu0_lower_pair(b, a);
    out[1] = vu0_upper_pair(b, a);
    out[2] = vu0_lower_pair(d, c);
    out[3] = vu0_upper_pair(d, c);
}
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
}

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

static __inline__ void flat_direction(vu0_q *direction, f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *direction = vu0_set_xyz(*direction, vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0)));
}

static __inline__ f32 paced(f32 rate, f32 factor, f32 step) {
    return rate * factor * step;
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ s32 is_loose(Hero *hero) {
    s32 loose = 0;

    if (length_xy(vu0_sub_xyz(hero->position, hero->f1ED4->position)) < hero->f1EE0 * 1.57f || 1.5f < hero->f2CC) {
        loose = 1;
    }
    return (u8)loose;
}

static __inline__ s32 has_turned(Hero *hero, f32 rise) {
    s32 turned = 0;

    if ((rise < 0.0f && 0.0f < ((f32 *)&hero->f130)[2]) || hero->f1EFC != 0) {
        turned = 1;
    }
    return (u8)turned;
}

/* State handler of the hero swinging from a target: turns and tilts him towards it, lets the stick pump the swing, keeps him on
   the rope's length, which springs towards its set value, and ends the first pull when the arc turns. push and at are read
   before they are set, as on the disc: only their w is left. */
void func_0052E7A8(Hero *hero) {
    f32 tilt[4];
    f32 rise, heading, length, change, limit;
    s32 below;
    vu0_q way, at, rope, offset, raw;

    if (hero->f648 & 2) {
        if (hero->f2EF0->f54 == 0x1F) {
            func_00524030(hero, 0x20, 10, 10.0f, 0);
            hero->f640 = 0.3f;
        }
    }
    rise = vu0_lane_z(hero->f130);
    if (hero->f1ED4 != 0 && hero->f1ED4->fAC != 0) {
        if (hero->f1ED4->fAC->f34 != 0) {
            heading = hero->f1ED4->fF8;
            if (90.0f < func_00454410(heading, hero->fB0[2])) {
                heading = func_00454328(heading, 3.1415927f);
            }
            func_00476678(&hero->f1EEC, &hero->f1EF8, heading, paced(D_0021DE74.value, 0.02f, hero->f25C4),
                          paced(D_0021DE74.value, 0.3f, hero->f25C4), 0.0f, 0);
        }
        hero->f17A0 = hero->f1EEC;
        func_0051CCC0(hero, 0, paced(D_0021DE74.value, 0.02f, hero->f25C4), paced(D_0021DE74.value, 0.3f, hero->f25C4),
                      paced(D_0021DE7C.value, 4.712389f, hero->f25C4));
        rope = vu0_sub_xyz(hero->f1ED4->position, hero->position);
        way = rope;
        vu0_normalize(&way);
        {
            f32 angle[4];
            vu0_q m[4];
            vu0_q inverse[4];

            rope = max_z(way, vu0_const_x(0x3E6B851F));
            qzero_r(angle);
            angle[2] = hero->fB0[2];
            euler_basis(m, angle);
            vu0_store_axis(&m[3]);
            copy_rows(inverse, m);
            swap_rows(inverse, inverse);

            rope = turned(rope, inverse);
            tilt[0] = -func_00454208(sqrt_asm(vec_x(rope) * vec_x(rope) + vec_z(rope) * vec_z(rope)), vec_y(rope));
            tilt[1] = func_00454208(vec_z(rope), vec_x(rope));
        }
        func_00476678(&hero->fB0[1], &hero->fC0[1], tilt[1], paced(D_0021DE74.value, 0.04f, hero->f25C4),
                      paced(D_0021DE74.value, 0.2f, hero->f25C4), paced(D_0021DE7C.value, 9.599311f, hero->f25C4), 0);
        func_00476678(&hero->fB0[0], &hero->fC0[0], tilt[0], paced(D_0021DE74.value, 0.04f, hero->f25C4),
                      paced(D_0021DE74.value, 0.2f, hero->f25C4), paced(D_0021DE7C.value, 9.599311f, hero->f25C4), 0);
        below = vu0_lane_z(hero->position) < ((f32 *)&hero->f1ED4->position)[2];
        if (hero->f1EDC != 0) {
            if (below != 0 && hero->f370 > 0x21 && 0.25f < hero->f2E08) {
                vu0_q push;

                {
                    f32 pace, top;

                    func_0051C2E8(hero, 0, 1.0f);
                    pace = paced(D_0021DE7C.value, 0.21f, hero->f25C4) * hero->f2E08;
                    top = paced(D_0021DE7C.value, 5.0f, hero->f25C4);
                    pace = top < pace ? top : pace;
                    flat_direction(&push, hero->f17A0, pace);
                }
                hero->f130 = vu0_add_xyz(hero->f130, push);
            }
            if (hero->f1EDC != 0) {
                vu0_q drag;

                if (is_loose(hero)) {
                    func_005253B8(hero, &hero->f130, &hero->f150, paced(D_0021DE80.value, 40.0f, hero->f25C4) * hero->f25C4);
                    if (hero->f1EFE != 0 && 0.0f < func_00525D80(hero, &hero->f130)) {
                        func_005253B8(hero, &hero->f130, &hero->f130, paced(D_0021DE80.value, 57.0f, hero->f25C4));
                    }
                }
                {
                    f32 loss = length_xyz(hero->f130) * paced(D_0021DE7C.value, 0.015f, hero->f25C4);

                    drag = vu0_scale_xyz(hero->f130, vu0_const_x(0xBF800000));
                    drag = vu0_resize_own_ones(&drag, loss);
                }
                hero->f130 = vu0_add_xyz(hero->f130, drag);
            }
        }
        if (hero->f1ED4 != 0 && hero->f1ED4->fAC != 0) {
            Rope *line = hero->f1ED4->fAC;
            f32 speed = length_xyz(hero->f130);

            limit = line->fC * hero->f25C4;
            if (limit < speed) {
                func_00476080(&speed, limit, paced(D_0021DE80.value, 15.0f, hero->f25C4));
                hero->f130 = vu0_resize_at(&hero->f130, speed);
            }
        }
        flat_direction(&at, func_00454328(hero->fB0[2], -1.5707964f), 0.15f);
        at = vu0_add_xyz(at, hero->position);
        offset = vu0_sub_xyz(vu0_add_xyz(at, hero->f130), hero->f1ED4->position);
        offset = vu0_resize_at(&offset, hero->f1EE4);
        raw = vu0_to_quad(offset);
        rope = raw;
        hero->f130 = vu0_sub_xyz(vu0_add_xyz(hero->f1ED4->position, rope), at);
        length = hero->f1EE4;
        func_004761C8(&hero->f1EE4, &hero->f1EE8, hero->f1EE0, hero->f1F04, hero->f1F08, hero->f1F0C);
        change = hero->f1EE4 - length;
        if (hero->f1EE4 < length_xyz(rope)) {
            rope = vu0_resize_at(&raw, change);
            hero->position = vu0_add_xyz(hero->position, rope);
        }
        if (hero->f1EFE != 0 && below != 0) {
            f32 pace;

            limit = paced(D_0021DE7C.value, 14.0f, hero->f25C4);
            pace = length_xy(hero->f130);
            if (pace < limit) {
                vu0_q push;

                func_004761C8(&pace, &hero->f1EF4, limit, paced(D_0021DE74.value, 0.047f, hero->f25C4),
                              paced(D_0021DE74.value, 0.3f, hero->f25C4), 0.0f);
                flat_direction(&push, hero->f1EEC, hero->f1EF4);
                hero->f130 = vu0_add_xyz(hero->f130, push);
            }
        }
        if (hero->f1EDC != 0 && hero->f2FE != 0 && has_turned(hero, rise)) {
            hero->f1EFE = 0;
        }
    }
}

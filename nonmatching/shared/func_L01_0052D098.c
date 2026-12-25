/* Not matching yet: SIZE ours 1116 / disc 1112 (tools/try_func.py func_L01_0052D098 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 count;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
} Params;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xC0];
    vu0_q fE0;
} Hero;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
} Particle;

extern s32 D_002239D0[2];
extern Hero *D_0023F810;
extern u8 *D_00298958[];
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern f32 func_00453BA0(f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern Particle *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* v moved by step. */
static __inline__ void move(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

/* x and y of v on a circle, z zero. */
static __inline__ void on_circle(vu0_q *v, f32 angle, f32 radius) {
    f32 pair[2];
    s32 vf15;
    f32 x, y;

    vu0_q lanes = vu0_call_c60(angle, vf15); pair[0] = vec_x(lanes); pair[1] = vec_x(__builtin_prot3w(lanes));
    y = radius * pair[0];
    x = radius * pair[1];
    *v = vu0_set_xyz(*v, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
}

static __inline__ vu0_q open_resize(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}
static __inline__ vu0_q in_resize(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}
static __inline__ vu0_q crossed(vu0_q v, vu0_q a) {
    vu0_cross_onto(&v, a);
    return v;
}
static __inline__ vu0_q sideways2(vu0_q v) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return crossed(up[0], v);
}
static __inline__ vu0_q sideways4(vu0_q v) {
    vu0_q up[1], r = vu0_rotated_axis();

    up[0] = r;
    vu0_cross_onto(&r, v);
    return r;
}
static __inline__ vu0_q sideways3(vu0_q v) {
    vu0_q up[1], r;
    s32 acc;

    up[0] = vu0_rotated_axis();
    r = up[0];
    return vu0_cross_acc(up[0], v, r, acc);
}
/* The direction at a right angle to v and to the vertical. */
static __inline__ vu0_q sideways(vu0_q v) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return vu0_cross_xyz(up[0], v, up[0]);
}

static __inline__ vu0_q copy_resize(vu0_q v, f32 length) {
    vu0_q r;

    vu0_resize_into(r, v, length);
    return r;
}
static __inline__ void sideways5(vu0_q *to, vu0_q v) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    *to = vu0_cross_xyz(up[0], v, up[0]);
}
static __inline__ void sideways6(vu0_q *to, vu0_q v, vu0_q w) {
    *to = vu0_cross_xyz(w, v, w);
}
/* Emits a jet of sparks: from the hero's hand while he is there, else from its fixed place. */
void func_L01_0052D098(Params params, void *hero) {
    vu0_q side;
    vu0_q at;
    s32 i;

    if (hero) {
        at = D_0023F810->f10;
        at = vu0_add_xyz(at, vu0_scale_xyz(D_0023F810->fE0, vu0_const_x(0x3ECCCCCD)));
    } else {
        at = vu0_pack(vu0_pair_const(0x439DCB85, 0x43D4D852), vu0_zw_const(0x42FD23D7));
        at = vu0_add_xyz(at, vu0_pack(vu0_pair_const(0xBDF5C28F, 0), vu0_zw_const(0xBEDC28F6)));
    }
    for (i = 0; i < params.count; i++) {
        vu0_q pos = at;
        vu0_q dir, way;
        f32 speed = func_004725D8(params.f14 * 0.016666668f, params.f18 * 0.016666668f);
        f32 pitch = func_00453BA0(func_004725D8(params.f4 * 0.017453292f, params.f4 * 0.017453292f));
        f32 yaw = func_00453BA0(func_004725D8(params.fC * 0.017453292f, params.fC * 0.017453292f));
        s32 life;
        f32 size;
        Particle *spark;

        way = func_004FE850(D_002239D0, speed, yaw, pitch);
        dir = way;
        if (hero) {
            f32 radius = func_004725D8(-0.15f, 0.15f);

            on_circle(&side, func_00472690(), radius);
            pos = vu0_add_xyz(pos, side);
        } else {
            vu0_q across, over, first, second;
            across = sideways(way);
            over = crossed(across, way);
            first = open_resize(across, func_004725D8(-0.2f, 0.2f));
            second = copy_resize(over, func_004725D8(-0.05f, 0.05f));
            pos = vu0_add_xyz(vu0_add_xyz(pos, first), second);
        }
        life = func_00472590(20, 40);
        size = func_004725D8(0.05f, 0.1f);
        spark = func_00494FC8(&pos, &dir, life, 2, 0x80041028, 0x41028, size * 210000.0f, size * 0.5f * 210000.0f, 35.0f, 0);
        if (spark) {
            spark->f3 = 0x44;
            spark->f2 = *D_00298958[35];
        }
    }
}

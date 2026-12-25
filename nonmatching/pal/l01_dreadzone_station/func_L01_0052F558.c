/* cflags: @divpad -mvu0-use-vf0-vf5 */
/* PAL near miss. BYTES 204/1112 (79 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_0052F558 nonmatching/pal/l01_dreadzone_station/func_L01_0052F558.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    s32 count;
    f32 pitch;
    s32 unk8;
    f32 yaw;
    s32 unk10;
    f32 slowest;
    f32 fastest;
} SparkShower;

extern u8 *D_0023F910;
extern s32 D_00223AD0;
extern u8 *D_00298A58[];
extern f32 func_00472EB8(f32, f32);
extern f32 func_004543B8(f32);
extern f32 func_00472F70(void);
extern s32 func_00472E70(s32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern u8 *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

#define vu0_pair_xy(x_word, y_word)                                      \
    __extension__({                                                      \
        u64 pair_;                                                       \
        s32 x_, y_;                                                      \
        __asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %1, %0"            \
                : "=r"(x_), "=r"(y_), "=r"(pair_)                        \
                : "i"(x_word), "i"(y_word));                             \
        pair_;                                                           \
    })

/* The vertical axis. */
static __inline__ Vector upward(void) {
    Vector up;
    vu0_q saved[1];

    up.q = vu0_rotated_axis();
    saved[0] = up.q;
    return up;
}

static __inline__ Vector cross(Vector a, Vector b) {
    Vector r;

    r.q = vu0_cross_xyz(b.q, a.q, b.q);
    return r;
}

static __inline__ Vector added(Vector a, Vector b) {
    a.q = vu0_add_xyz(a.q, b.q);
    return a;
}

static __inline__ Vector resized(Vector v, f32 length) {
    Vector r;

    r.q = vu0_resize_own(v.q, length);
    return r;
}

static __inline__ vu0_q lanes_scaled(vu0_q v, f32 angle, f32 length) {
    struct {
        f32 x, y;
    } pair;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair.x = vec_x(lanes);
    pair.y = vec_x(__builtin_prot3w(lanes));
    return vu0_set_xyz(v, vu0_pack(vu0_pair_floats(pair.y * length, pair.x * length), vu0_pair_const(0, 0)));
}

/* Throws a shower of sparks, from the hero or from a fixed place in the level. */
void func_L01_0052F558(SparkShower shower, s32 at_hero) {
    Vector position;
    Vector velocity;
    vu0_q offset;
    Vector direction;
    vu0_q origin;
    Vector side;
    Vector above;
    Vector side_step;
    Vector above_step;
    f32 speed;
    f32 yaw;
    f32 pitch;
    f32 length;
    f32 size;
    s32 life;
    s32 i;
    u8 *spark;
    u8 *hero;

    if (at_hero) {
        hero = D_0023F910;
        origin = *(vu0_q *)(hero + 0x10);
        origin = vu0_add_xyz(origin, vu0_scale_xyz(*(vu0_q *)(hero + 0xE0), vu0_scalar(0x3ECCCCCD)));
    } else {
        origin = vu0_pack(vu0_pair_xy(0x439DCB85, 0x43D4D852), vu0_zw_const(0x42FD23D7));
        origin = vu0_add_xyz(origin, vu0_pack(vu0_pair_xy(0xBDF5C28F, 0), vu0_zw_const(0xBEDC28F6)));
    }
    for (i = 0; i < shower.count; i++) {
        position.q = origin;
        speed = func_00472EB8(shower.slowest * 0.020000001f, shower.fastest * 0.020000001f);
        pitch = func_004543B8(func_00472EB8(shower.pitch * 0.017453292f, shower.pitch * 0.017453292f));
        yaw = func_004543B8(func_00472EB8(shower.yaw * 0.017453292f, shower.yaw * 0.017453292f));
        direction.q = func_004FF8C0(&D_00223AD0, speed, yaw, pitch);
        velocity = direction;
        if (at_hero) {
            length = func_00472EB8(-0.15f, 0.15f);
            offset = lanes_scaled(offset, func_00472F70(), length);
            position.q = vu0_add_xyz(position.q, offset);
        } else {
            side = cross(direction, upward());
            above = cross(direction, side);
            side_step = resized(side, func_00472EB8(-0.2f, 0.2f));
            above_step = resized(above, func_00472EB8(-0.05f, 0.05f));
            position = added(added(position, side_step), above_step);
        }
        life = func_00472E70(0x11, 0x21);
        size = func_00472EB8(0.05f, 0.1f);
        spark = func_00495C00(&position.q, &velocity.q, life, 2, 0x80041028, 0x41028, size * 210000.0f, size * 0.5f * 210000.0f, 35.0f, 0);
        if (spark != 0) {
            spark[3] = 0x44;
            spark[2] = *D_00298A58[0x8C / 4];
        }
    }
}

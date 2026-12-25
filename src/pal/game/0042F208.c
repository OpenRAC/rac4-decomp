/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    union {
        vu0_q q;
        struct {
            f32 x;
            f32 y;
            f32 z;
        } f;
    } pos;
    u8 pad20[0xBC - 0x20];
    s16 oclass;
} Moby;

extern s32 D_00222010;
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472F70(void);
extern s32 func_00472E70(s32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern vu0_q func_004FF948(void *, f32, f32);
extern void func_00492D48(vu0_q *, vu0_q *, s32, s32, s32, f32);
extern u8 *func_004953B0(vu0_q *, vu0_q *, s32);
extern void func_0042F160(void *);

static inline void put_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static inline void put_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static inline void put_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

static inline f32 times(f32 a, f32 b) {
    return a * b;
}

static inline void lift(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

static inline void add_to(vu0_q *v, vu0_q other) {
    *v = vu0_add_xyz(*v, other);
}

/* Bursts a destroyed object apart: glowing sparks and a cloud of particles, more of both when it is big. */
void func_0042F208(Moby *moby, s32 big) {
    vu0_q velocity;
    vu0_q drift;
    vu0_q place;
    vu0_q out;
    s32 i;
    f32 a;

    for (i = 0; i < (big ? 40 : 20);) {
        i++;
        velocity = func_004FF8C0(&D_00222010, func_00472EB8(0.0f, 0.37f), func_00472F70(), func_00472F70());
        lift(&velocity, func_00472EB8(0.35f, 0.6f));
        add_to(&velocity, moby->pos.q);
        drift = func_004FF8C0(&D_00222010, func_00472EB8(0.002f, 0.020000001f), func_00472F70(), func_00472F70());
        func_00492D48(&velocity, &drift, 0x4F20507F, 0x102F, func_00472E70(25, 47), 150000.0f);
    }
    for (i = 0; i < (big ? 50 : 30);) {
        i++;
        put_x(&place, vu0_load_f(&moby->pos.f.x) + func_00472F10(0.0f, 0.15f));
        put_y(&place, vu0_lane_y(moby->pos.q) + func_00472F10(0.0f, 0.15f));
        put_z(&place, vu0_lane_z(moby->pos.q) + func_00472F10(0.0f, 0.15f));
        a = times(func_00472EB8(0.9f, 1.1f), 0.16000001f);
        out = func_004FF948(&D_00222010, a, func_00472F70());
        put_z(&out, times(func_00472EB8(0.9f, 1.1f), 0.18f));
        func_004953B0(&place, &out, 250);
    }
    if (big) {
        func_0042F160(moby);
    }
}

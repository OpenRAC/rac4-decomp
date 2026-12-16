/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -mvu0-use-vf0-vf2 */
/* C adapted from the rac3 decomp. */
#include "common.h"


typedef int s128 __attribute__((mode(TI)));

typedef int s128_00462FD0 __attribute__((mode(TI)));

typedef int Q_004668A0 __attribute__((mode(TI)));

typedef int Quad_4669B0 __attribute__((mode(TI)));

typedef int Q_00466E40 __attribute__((mode(TI)));

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_466F50;

typedef int Q_00468468 __attribute__((mode(TI)));

typedef int Q_00468A68 __attribute__((mode(TI)));


typedef int Q_00469C18 __attribute__((mode(TI)));
typedef struct {
    Q_00469C18 velocity;
    f32 phase;
    s16 h14, h16;
    u8 type;
    u8 pad[3];
    s32 value;
} Vars_00469C18;
extern u8 *D_00276748[];

static __inline__ s32 remainder_00469C18(s32 value, s32 divisor) {
    return value % divisor;
}
u8 *func_L00_0060FEB8(Q_00469C18 *pos, Q_00469C18 *vel, u8 type, s32 value) {
    extern u8 *func_L00_00607800(s32);
    extern u32 func_L00_005EA8B8(f32, f32, f32, f32);
    extern f32 func_L00_005E6118(f32, f32);
    extern u8 func_001633D0(void);
    u8 *p = func_L00_00607800(42);
    Vars_00469C18 *v;
    if (p != 0) {
        *(Q_00469C18 *)(p + 0x10) = *pos;
        v = (Vars_00469C18 *)(p + 0x20);
        *(Q_00469C18 *)(p + 0x20) = *vel;
        *(u32 *)(p + 4) = func_L00_005EA8B8(0.7f, 0.7f, 0.7f, 0.08f);
        p[1] = 0;
        p[9] = 0x44;
        p[3] = 0x44;
        v->phase = func_L00_005E6118(0.0f, 1.0f);
        p[8] = (s32)(v->phase * 256.0f);
        p[2] = D_00276748[0][func_001633D0() & 7];
        v->type = type;
        v->h14 = 0;
        v->h16 = 0;
        if (type < 5) {
            *(f32 *)(p + 0xC) = func_L00_005E6118(7000.0f, 10000.0f);
            *(s16 *)(p + 0xA) = 18 - remainder_00469C18(func_001633D0(), 15);
        } else {
            *(s16 *)(p + 0xA) = 18;
            *(f32 *)(p + 0xC) = 10000.0f;
        }
        v->value = value;
    }
    return p;
}

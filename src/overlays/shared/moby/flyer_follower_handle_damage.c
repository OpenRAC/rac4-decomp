/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u128 zero_vector_short[];
extern void func_00488BD0();
extern void func_L00_0056F648(u128 a0, s32 a1, s32 a2, s32 a3, f32 f12, f32 f13, f32 f14, f32 f15,
                              s32 t0, s32 t1, s32 t2, s32 t3,
                              s32 k0, s32 k1, s32 k2, s32 k3, s32 k4, s32 k5, s32 k6, s32 k7, s32 k8, s32 k9,
                              s32 k10, s32 k11, s32 k12, s32 k13, s32 k14, s32 k15, s32 k16, s32 k17, s32 k18, s32 k19,
                              u128 last);
extern void func_L00_005E6720(void *);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void func_L00_00693A68(void *arg0, s32 arg1);
extern s32 moby_handle_hit(void *p);

// Return 1 when the object's +0x210 float is above zero; otherwise run its setup calls and return 0.
s32 flyer_follower_handle_damage(u8 *arg0) {
    u8 *s0;

    s0 = *(u8 **)(arg0 + 0xAC);
    moby_handle_hit(arg0);
    if (*(f32 *)(s0 + 0x210) <= 0.0f) {
        func_L00_0056F648(*(u128 *)(arg0 + 0x10), 0, 0xA, 5, 0.400000006f, 0.0f, 0.0f, 2.0f,
                          0xA, 0xF, 0, 0,
                          0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                          zero_vector_short[0]);
        func_L00_0066D220(0, 0, arg0);
        func_L00_005E6720(arg0);
        func_00488BD0(arg0);
        func_L00_00693A68(arg0, 0);
        return 0;
    }
    return 1;
}

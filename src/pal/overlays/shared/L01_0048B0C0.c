#include "common.h"
#include "pal/moby_hit_lookup.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_00473A88(void *object, u8 state, s32 type);
extern s32 func_004E1F90(s32, s32, void *);
extern void func_0047BC58(u8 *, s32, u128, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32,
                          s32, s32, u8 *, s32);
extern void func_0046BDD0(void *);

/* Calls func_00473A88 when byte +0x20 is 0; then, if the hit record in slot +0x2C of D_002424C0 points back at the moby and func_004756A8__pal accepts it, calls func_004E1F90, func_0047BC58 with fixed values and func_0046BDD0. */
void func_L01_0048B0C0__pal(u8 *moby) {
    u8 *hit;

    if (moby[0x20] == 0) {
        func_00473A88(moby, 1, -1);
    }
    if (moby[0x2C] == 0xFF || (&D_002424C0[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = func_004756A8__pal(moby, 0x0FFFFFFF, 0);
    }
    if (hit != NULL) {
        func_004E1F90(0, 0, moby);
        func_0047BC58(moby, -1, 0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                      0, 3, 0, 0);
        func_0046BDD0(moby);
    }
}

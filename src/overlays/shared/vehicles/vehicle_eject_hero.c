#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern s32 D_00222260;
extern void func_L00_005B5EE8(void *, void *, u128, s32);
extern void func_L00_00606670(void *);
extern void func_L00_006C6AA8(void *, void *, void *, s32, s32, s32, s32, s32);
extern void func_L00_006EF830(void *, void *, s32, s32);
extern void func_L00_006EFD20(void *, void *, s32, s32);
extern u128 vehicle_find_exit_position(void *, s32);

/* Update the object's state word for the given target, then run the follow-up handlers. */
void vehicle_eject_hero(u8 *s0, u8 *s1) {
    u128 tmp;

    if (*(s32 *)(s0 + 0x2B8) == (s32)s1) {
        *(s32 *)(s0 + 0x2D8) = *(s32 *)(s0 + 0x2D8) | 2;
        func_L00_006EFD20(s0, s1, 1, 0);
    } else if (*(s32 *)(s0 + 0x2BC) == (s32)s1) {
        func_L00_006EF830(s0, s1, 1, 0);
    }
    func_L00_00606670(*(void **)(s1 + 0x2F00));
    *(s32 *)(s0 + 0x308) = s1[0x2FEA] + 1;
    if ((*(s32 *)(s0 + 0x2D8) & 0x10000000) == 0) {
        tmp = vehicle_find_exit_position(s0, 1);
        if (*(s16 *)(*(u8 **)(s0 + 0x2B0) + 0xBC) == 0x2054) {
            func_L00_005B5EE8(&D_00222260, s1, *(u128 *)(s1 + 0xA0), 0);
        }
        func_L00_006C6AA8(s1, &tmp, s1 + 0xB0, *(s32 *)(s1 + 0x25CC), 1, 0, 0, 1);
        func_L00_005B5EE8(&D_00222260, s1, tmp, 1);
    }
}

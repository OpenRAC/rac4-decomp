#include "common.h"

/* Passes the 128-bit point to func_004312D0, then stores it at offset 0x70 of the object that moby holds at offset 0xAC. */
typedef int u128 __attribute__((mode(TI)));
extern void func_004312D0(u128, s32, void *, s32);

/* Calls func_004312D0 with the point, the extra argument, the launcher's variables and 6, then
   stores the point at +0x70 of the variables. */
void func_00431568(void *moby, u128 point, s32 arg2) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0xAC);
    func_004312D0(point, arg2, pvars, 6);
    *(u128 *)((u8 *)pvars + 0x70) = point;
}

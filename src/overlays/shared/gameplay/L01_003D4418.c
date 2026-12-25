#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern vu0_q func_0047ADF0(vu0_q, vu0_q, f32);
extern void func_L00_005F1778(void *, void *, s32);
extern s32 coll_test_line(void *, void *, s32, void *, s32);

/* Returns whether nothing blocks the line from just above the drone to the vehicle's moby. */
s32 func_L01_003D4418(u8 *moby, u8 *vehicle) {
    vu0_q target;
    vu0_q res;

    res = func_0047ADF0(*(vu0_q *)(moby + 0x10), *(vu0_q *)(moby + 0x10), -0.5f);
    func_L00_005F1778(*(void **)(vehicle + 0x2B0), &target, 0);
    return coll_test_line(&res, &target, 0x1002, *(void **)(vehicle + 0x2B0), 0) == 0;
}

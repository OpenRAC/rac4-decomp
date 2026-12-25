/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
typedef long long s128;
extern s128 func_0047B728(s128, s128, f32);
extern void func_L00_005F4188(s32, void *, s32);
extern s32 coll_test_line(s128 *, void *, s32, s32, s32);
/* Returns whether nothing blocks the line from just above the drone to the vehicle's moby. */
s32 func_L01_003D4778(void *moby, void *vehicle) {
    s128 sp0;
    s128 value = *(s128 *)((u8 *)moby + 0x10);
    s128 result = func_0047B728(value, value, -0.5f);
    func_L00_005F4188(*(s32 *)((u8 *)vehicle + 0x2B0), &sp0, 0);
    return coll_test_line(&result, &sp0, 0x1002, *(s32 *)((u8 *)vehicle + 0x2B0), 0) == 0;
}


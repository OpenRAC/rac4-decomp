/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
typedef long long s128;
extern s128 func_0047B728(s128, s128, f32);
extern s32 coll_test_line(s128 *, void *, s32, s32, s32);
/* Returns 1 when a line test from half a unit off the moby to the player at +0xF0 hits nothing;
   0 if it hits or there is no player. */
s32 func_L01_00427208(void *moby, void *player) {
    s128 start, position;
    s32 clear;
    if (player) {
        position = *(s128 *)((u8 *)moby + 0x10);
        start = func_0047B728(position, position, -0.5f);
        clear = coll_test_line(&start, (u8 *)player + 0xF0, 0x1002, 0, 0) == 0;
    } else {
        clear = 0;
    }
    return clear;
}

/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00653498();
s32 func_006534A8();
s32 func_006534B8(void);
s32 func_L00_00696588(s32);
s32 func_L01_006538A8(s32, s32);


/* Returns 1 when the given world is ready: it is the current one, or it is the pending one and
   its load has finished. Otherwise requests it if not pending, and returns 0. */
s32 func_L01_005840A8(s32 world) {
    s32 ready;

    ready = 1;
    if (func_00653498() != world) {
        if (func_006534A8() == world) {
            ready = 0;
            if (func_006534B8() == 0) {
                if (func_L00_00696588(0) != 0) {
                    return 1;
                }
                goto block_6;
            }
            return ready;
        }
        func_L01_006538A8(world, 1);
block_6:
        ready = 0;
        return ready;
    }
    return ready;
}

/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_00653498();
s32 func_006534A8();
s32 func_006534B8(void);
s32 func_L00_00696588(s32);
s32 mission_world_request_load(s32, s32);


/* Returns 1 when the given world is ready: it is the current one, or it is the pending one and
   its load has finished. Otherwise requests it if not pending, and returns 0. */
s32 mission_world_is_ready(s32 world) {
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
        mission_world_request_load(world, 1);
block_6:
        ready = 0;
        return ready;
    }
    return ready;
}

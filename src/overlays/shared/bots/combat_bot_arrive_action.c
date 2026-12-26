#include "common.h"
#include "names/levels.h"



void func_00591BD8(u8 *, s32, s32);


/* Action callback: on event 4 returns the object to state 2. Returns 1. */
s32 combat_bot_arrive_action(s32 moby, s32 event) {
    if (event == 4) {
        func_00591BD8((u8 *)moby, 2, 2);
    }
    return 1;
}

#include "common.h"
#include "names/levels.h"



void func_00591BD8(u8 *, s32, s32);


/* Action callback: on event 4 (action ended) returns the trooper to state 3, mode 3. Always
   returns 1. */
s32 route_trooper_action_end_callback(s32 moby, s32 event) {
    if (event == 4) {
        func_00591BD8((u8 *)moby, 3, 3);
    }
    return 1;
}

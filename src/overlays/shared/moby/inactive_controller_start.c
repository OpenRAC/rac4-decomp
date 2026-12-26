#include "common.h"
#include "names/levels.h"

extern void func_0053C1C8(s32, s32, s32);
/* Sets the moby to state 1. */
void inactive_controller_start(s32 moby) {
    func_0053C1C8(moby, 1, -1);
}

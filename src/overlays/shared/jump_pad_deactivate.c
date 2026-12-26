#include "common.h"
#include "names/levels.h"

extern void func_00591BD8(s32, s32, s32);
/* Puts the moby in state 1. */
void jump_pad_deactivate(s32 moby) {
    func_00591BD8(moby, 1, -1);
}

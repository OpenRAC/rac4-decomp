#include "common.h"
#include "names/levels.h"

extern void func_005A9968(s32, s32, s32);
/* Calls func_005A9968 with the two arguments and mode 1. */
void moby_mover_fly_to(s32 a0, s32 a1) {
    func_005A9968(a0, a1, 1);
}

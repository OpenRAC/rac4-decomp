#include "common.h"
/* Stores a team number in the pvars of a team barrier moby, when it has pvars. */
void func_L41_00448B00(void *moby, s32 team) {
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    if (vars != NULL) {
        (*(s32 *)((u8 *)(vars) + 0x1C)) = team;
    }
}

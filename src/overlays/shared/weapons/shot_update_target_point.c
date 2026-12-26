#include "common.h"
#include "names/levels.h"
s32 moby_get_aim_point(s32, void *, s32);    /* extern */

/* Stores the point of the vars' tracked moby at offset 0x30, if there is one. */
void shot_update_target_point(s32 arg0, void *vars) {
    s32 tracked;

    tracked = (*(s32 *)((u8 *)(vars) + 0x10));
    if (tracked != 0) {
        moby_get_aim_point(tracked, vars + 0x30, 0);
    }
}

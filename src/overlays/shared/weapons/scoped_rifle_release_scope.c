#include "common.h"
#include "names/levels.h"

extern void func_00574AC0(s32);
extern void scoped_rifle_restore_view_angles(s32, s32);

/* While the weapon is past its first state, restores the hero's scope settings, releases the
   handle at +0x20 of the pvars and sets it to -1. */
void scoped_rifle_release_scope(void *moby, s32 hero, void *pvars) {
    s32 handle;

    if (*(u8 *)((u8 *)moby + 0x20) != 0) {
        scoped_rifle_restore_view_angles(hero, 1);
        handle = *(s32 *)((u8 *)pvars + 0x20);
        if (handle >= 0) {
            func_00574AC0(handle);
        }
        *(s32 *)((u8 *)pvars + 0x20) = -1;
    }
}

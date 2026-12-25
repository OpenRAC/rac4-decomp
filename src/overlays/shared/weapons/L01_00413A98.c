#include "common.h"

extern void func_00574AC0(s32);
extern void func_L01_00413990(s32, s32);

/* While the weapon is past its first state, restores the hero's scope settings, releases the
   handle at +0x20 of the pvars and sets it to -1. */
void func_L01_00413A98(void *moby, s32 hero, void *pvars) {
    s32 handle;

    if (*(u8 *)((u8 *)moby + 0x20) != 0) {
        func_L01_00413990(hero, 1);
        handle = *(s32 *)((u8 *)pvars + 0x20);
        if (handle >= 0) {
            func_00574AC0(handle);
        }
        *(s32 *)((u8 *)pvars + 0x20) = -1;
    }
}

#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u32 moby_array_end;
extern s32 guber_local_creator_id_l01;
extern void *guber_alloc_level(s32, s32, s32);
extern void *func_L00_005FE7C0(s32);
extern void func_L00_006AA598(void *, s32);

// Allocate an object of kind 6 for moby (if in range) and fill its header.
void *moby_guber_alloc_kind_6(u32 moby, s32 arg1, s32 arg2) {
    u8 *guber;

    if (moby >= moby_array_end) {
        return 0;
    }
    guber = guber_alloc_level(6, arg1 != -1 ? arg1 : guber_local_creator_id_l01, -1);
    if (guber != 0) {
        *(u32 *)(guber + 0x18) = moby;
        *(u16 *)(guber + 0x1C) = *(u16 *)(moby + 0x34);
        *(s32 *)(guber + 0x20) = *(s32 *)((u8 *)func_L00_005FE7C0(moby) + 8);
        func_L00_006AA598(guber, moby);
        guber[0x2C] = arg2;
    }
    return guber;
}

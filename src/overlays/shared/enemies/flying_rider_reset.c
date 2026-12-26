/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

extern s32 spawn_effect_class_dispatch(s32 unused0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void moby_unit_enable(u8 *obj);
extern s32 D_222920[];

/* Resets the object: clears its target fields, shows the linked moby at vars+0x450 again, enters
   state 1 and registers it. */
void flying_rider_reset(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *link;
    u8 *link_again;
    u8 *link_third;

    vars[0x47D] = 0;
    *(s32 *)(vars + 0x470) = 0;
    vars[0x47E] = 0xFF;
    moby_unit_enable(moby);
    link = *(u8 **)(vars + 0x450);
    *(u16 *)(link + 0x34) = *(u16 *)(link + 0x34) & 0xFFBE;
    link_again = *(u8 **)(vars + 0x450);
    *(u16 *)(link_again + 0x34) = *(u16 *)(link_again + 0x34) | (*(u16 *)(*(u8 **)(link_again + 0x24) + 0x44) & 0x1000);
    link_third = *(u8 **)(vars + 0x450);
    *(s32 *)(link_third + 0x98) = *(s32 *)(*(u8 **)(link_third + 0x24) + 0x10);
    moby_set_state_level(moby, 1, 1);
    spawn_effect_class_dispatch((s32)D_222920, (s32)moby, (s32)(moby + 0x10), (s32)(moby + 0xF0), (s32)(vars + 0x450), 1, 0);
}

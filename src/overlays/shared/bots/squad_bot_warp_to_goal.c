/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"
typedef int u128 __attribute__((mode(TI)));
extern u8 *func_005A5278(void);
extern s32 squad_member_goal_is_visible(s32);
extern s32 spawn_effect_class_dispatch(s32, s32, s32, s32, s32, s32, s32);
extern void *func_00595D00(void *);
extern u8 D_00222B20[];

/* If the bot's squad slot passes `squad_member_goal_is_visible`, moves the moby to the slot's stored spot,
   probably a warp back to formation, and returns 1; otherwise returns 0. */
s32 squad_bot_warp_to_goal(u8 *moby) {
    u8 *squad = func_005A5278();
    u8 *vars = *(u8 **)(moby + 0xAC);
    void *record;
    if (squad_member_goal_is_visible(*(u8 *)(vars + 0x672)) != 0) {
        *(u128 *)(moby + 0x10) = *(u128 *)(squad + *(u8 *)(vars + 0x672) * 0x10 + 0xB0);
        spawn_effect_class_dispatch((s32)D_00222B20, (s32)moby, (s32)(moby + 0x10), (s32)(moby + 0xF0), (s32)(vars + 0x6C8), *(s32 *)(vars + 0x6C8) != 0, 0);
        record = func_00595D00(moby);
        if (record != 0) *(s32 *)((u8 *)record + 4) |= 0x800;
        return 1;
    }
    return 0;
}

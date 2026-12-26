#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 weapon_is_owned(u8 *a0, s32 a1);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 dpad_commands[];
s32 D_0021F728 = 0;

// Returns whether entry arg0 of `dpad_commands` has a zero first word when both flags are clear, else the inverted bit test on the state.
u8 dpad_hud_is_direction_disabled(s32 arg0) {
    if (is_online_game == 0 && D_0021EDD8 == 0) {
        return *(s32 *)((u8 *)dpad_commands + arg0 * 0xC) == 0;
    }
    return (u8)(weapon_is_owned(*(u8 **)((u8 *)local_hero_get(gui_context_current()) + 0x26E4), ((s32 *)&D_0021F728)[arg0]) ^ 1);
}

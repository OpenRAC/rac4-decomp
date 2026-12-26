#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern u8 dpad_hud_states[];
extern s32 gui_context_current(void);
extern s32 ui_player_get_weapon_override(s32);
extern s32 ui_value_approach_or_snap(f32 *, f32);
extern void dpad_hud_apply_fade(void);

static inline u32 address(u32 base, u32 offset)
{
    return base + offset;
}

/* Fades the panel's visibility factor toward shown or hidden according to a byte of the player's
   UI record, and reapplies the layout while it changes. */
void dpad_hud_fade_visibility(void)
{
    s32 player = gui_context_current();
    f32 *visibility = (f32 *)address(address((u32)dpad_hud_states, (u32)player * 0x64), 8);
    f32 target = (u8)(ui_player_get_weapon_override(player) ^ 1);
    if (ui_value_approach_or_snap(visibility, target))
        dpad_hud_apply_fade();
}

#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 quick_select[];
extern s32 gui_context_current(void);
extern s32 weapon_get_display_color(s32, s32);
extern s32 ui_player_get_equipped_weapon(s32);

/* Returns a weapon entry's color, dimmed in split screen when the other player is using that
   weapon. */
u32 quick_select_weapon_color(s32 weapon)
{
    s32 player = gui_context_current();
    u32 color = weapon_get_display_color(player, weapon);
    u32 current, other;
    u32 alpha;
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        current = (u32)quick_select + (u32)player * 0xB8;
        other = (u32)quick_select + 0xB8;
        if (player)
            other = (u32)quick_select;
        if (*(s32 *)(current + 0x24) == 0 &&
            (!*(s32 *)(other + 0x24) || weapon != 2) &&
            weapon != 14 && weapon == ui_player_get_equipped_weapon((u32)player < 1)) {
            alpha = color >> 24;
            color = ((u32)(s32)((f32)alpha * 0.2f) << 24) | (color & 0xFFFFFF);
        }
    }
    return color;
}

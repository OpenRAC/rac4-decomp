#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 is_online_game;
extern void *local_hero_get_pal(s32);
extern void *weapon_def_get_pal(s32, s32);
extern s32 weapon_get_level_pal(void *, s32);
extern u32 ui_palette_get_color(s32, s32);
extern f32 math_unlerp_clamped(f32, f32, f32);
extern s32 color_mix_pal(s32, s32, f32);

/* Returns the color to draw a weapon name in: a level-blended palette color for high upgrade
   levels, gray 0x80D0D0D0 below them, or a fixed palette color for items that do not level. */
s32 weapon_get_display_color(s32 player, s32 weapon_id)
{
    void *hero;
    s32 level;
    s32 color;

    if (is_online_game != 1) {
        player = 0;
    }
    hero = local_hero_get_pal(player);
    if (*(u8 *)((u8 *)weapon_def_get_pal(weapon_id, 0) + 0x28) != 0) {
        level = weapon_get_level_pal(*(void **)((u8 *)hero + 0x26E4), weapon_id);
        if (is_online_game == 1 ? level > 0 : level >= 10) {
            s32 second;
            f32 blend;
            color = ui_palette_get_color(0, 0);
            if (is_online_game != 1) {
                second = ui_palette_get_color(5, 0);
                blend = math_unlerp_clamped((f32)level, 10.0f, 98.0f);
                color = color_mix_pal(color, second, blend);
            }
        } else
            color = 0x80D0D0D0;
    } else
        color = ui_palette_get_color(4, 3);
    return color;
}

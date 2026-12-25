#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 is_online_game;
extern void *func_00511CC0(s32);
extern void *func_0054A290(s32, s32);
extern s32 func_005492C0(void *, s32);
extern u32 func_00499650(s32, s32);
extern f32 math_unlerp_clamped(f32, f32, f32);
extern s32 func_00454480(s32, s32, f32);

/* Returns the color to draw a weapon name in: a level-blended palette color for high upgrade
   levels, gray 0x80D0D0D0 below them, or a fixed palette color for items that do not level. */
s32 func_004997D0(s32 player, s32 weapon_id)
{
    void *hero;
    s32 level;
    s32 color;

    if (is_online_game != 1) {
        player = 0;
    }
    hero = func_00511CC0(player);
    if (*(u8 *)((u8 *)func_0054A290(weapon_id, 0) + 0x28) != 0) {
        level = func_005492C0(*(void **)((u8 *)hero + 0x26E4), weapon_id);
        if (is_online_game == 1 ? level > 0 : level >= 10) {
            s32 second;
            f32 blend;
            color = func_00499650(0, 0);
            if (is_online_game != 1) {
                second = func_00499650(5, 0);
                blend = math_unlerp_clamped((f32)level, 10.0f, 98.0f);
                color = func_00454480(color, second, blend);
            }
        } else
            color = 0x80D0D0D0;
    } else
        color = func_00499650(4, 3);
    return color;
}

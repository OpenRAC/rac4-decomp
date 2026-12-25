#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 is_online_game;
extern s8 *match_rules;
extern u8 *match_setup;
extern s32 current_level;
extern s32 func_00526DC0(s32, s32);
extern void func_00526F20(s32, s32);
extern void func_00526FD8(s32, s32, s32);

/* In multiplayer, queues the next help message the hero has not been shown, in a fixed order. */
void func_00525CB0(s32 hero)
{
    s32 shown;
    s32 level;

    if (is_online_game != 1) {
        return;
    }
    if (func_00526DC0(hero, 0) == 0) {
        func_00526F20(hero, 0);
        return;
    }
    if (func_00526DC0(hero, 2) == 0 && func_00526DC0(hero, 3) == 0) {
        func_00526FD8(hero, 2, 3);
        return;
    }
    if (func_00526DC0(hero, 1) == 0) {
        func_00526F20(hero, 1);
        return;
    }
    shown = func_00526DC0(hero, 4);
    level = current_level;
    if (shown == 0 && match_rules[9] != 0) {
        func_00526F20(hero, 4);
        return;
    }
    level = current_level;
    if (level % 10 < 6) {
        if (func_00526DC0(hero, 5) == 0) {
            if (match_setup[0x1A9] != 2) {
                func_00526F20(hero, 5);
                return;
            }
        }
    }
    if (current_level % 10 >= 6) {
        return;
    }
    if (func_00526DC0(hero, 0x14) != 0) {
        return;
    }
    if (match_setup[0x1A9] != 2) {
        func_00526F20(hero, 0x14);
    }
}

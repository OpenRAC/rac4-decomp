#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 is_online_game;
extern s8 *match_rules;
extern u8 *D_L00_0021E070;
extern s32 current_level;
extern s32 hero_help_message_was_shown(s32, s32);
extern void mp_help_queue_message(s32, s32);
extern void mp_help_show_by_camera(s32, s32, s32);

/* In multiplayer, queues the next help message the hero has not been shown, in a fixed order. */
void hero_queue_next_help_message(s32 hero)
{
    s32 shown;
    s32 level;

    if (is_online_game != 1) {
        return;
    }
    if (hero_help_message_was_shown(hero, 0) == 0) {
        mp_help_queue_message(hero, 0);
        return;
    }
    if (hero_help_message_was_shown(hero, 2) == 0 && hero_help_message_was_shown(hero, 3) == 0) {
        mp_help_show_by_camera(hero, 2, 3);
        return;
    }
    if (hero_help_message_was_shown(hero, 1) == 0) {
        mp_help_queue_message(hero, 1);
        return;
    }
    shown = hero_help_message_was_shown(hero, 4);
    level = current_level;
    if (shown == 0 && match_rules[9] != 0) {
        mp_help_queue_message(hero, 4);
        return;
    }
    level = current_level;
    if (level % 10 < 6) {
        if (hero_help_message_was_shown(hero, 5) == 0) {
            if (D_L00_0021E070[0x1A9] != 2) {
                mp_help_queue_message(hero, 5);
                return;
            }
        }
    }
    if (current_level % 10 >= 6) {
        return;
    }
    if (hero_help_message_was_shown(hero, 0x14) != 0) {
        return;
    }
    if (D_L00_0021E070[0x1A9] != 2) {
        mp_help_queue_message(hero, 0x14);
    }
}

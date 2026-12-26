/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 hero_help_message_was_shown(s32 a0, s32 a1);
void mp_help_show_by_camera(s32 a0, s32 a1, s32 a2);

/* Queues the first-time hint messages that belong to weapons 8, 0x11 and 5 when one of them is
   given; the pairs 0xD/0xE, 0x1E/0x1F and 0x26/0x27 are offered on every call. */
void hero_queue_weapon_hints(s32 hero, s32 weapon_id) {
    if (weapon_id == 8) {
        if (hero_help_message_was_shown(hero, 0xD) == 0) {
            hero_help_message_was_shown(hero, 0xE);
        }
    }
    mp_help_show_by_camera(hero, 0xD, 0xE);
    if ((weapon_id == 0x11) && (hero_help_message_was_shown(hero, 0x1E) == 0)) {
        hero_help_message_was_shown(hero, 0x1F);
    }
    mp_help_show_by_camera(hero, 0x1E, 0x1F);
    if ((weapon_id == 5) && (hero_help_message_was_shown(hero, 0x26) == 0)) {
        hero_help_message_was_shown(hero, 0x27);
    }
    mp_help_show_by_camera(hero, 0x26, 0x27);
}

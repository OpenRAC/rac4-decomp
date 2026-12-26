#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 timer_tick(s32 *);
extern s32 pad_button_remap_for_player();
typedef struct { u8 pad[0xA8]; u8 camera_modes[0x100]; } GameSettings;
extern GameSettings game_settings;
extern s32 is_online_game;

/* Puts the hero into action 1 once control 4 has been held until the timer at 0x2F9C runs out,
   if the current state allows it. While the control is not held the timer is reloaded with 5
   frames (when `is_online_game` is 1) or 10. */
void hero_check_hold_for_action_1(u8 *hero) {
    s32 (*set_action)(void *, s32, s32, s32, s32);
    s32 (*is_blocked)(void *);
    s32 value;

    if (*(s16 *)(hero + 0x3BA) == 0) {
        if ((*(s32 *)(*(s32 *)(hero + 0x2F00) + 0x1A0) & pad_button_remap_for_player(4, *(s32 *)(hero + 0x2F10))) != 0) {
            if (timer_tick((s32 *)(hero + 0x2F9C)) != 0) {
                if (*(s32 *)(hero + 0x370) > 0) {
                    if ((game_settings.camera_modes[*(s32 *)(hero + 0x2F10)] != 2) ||
                        (*(s32 *)(hero + 0x2318) == 5)) {
                        if (*(s32 *)(hero + 0x25D4) != 0x14) {
                            is_blocked = *(void **)(*(s32 *)(hero + 0x14) + 0x50);
                            if (is_blocked(hero) == 0) {
                                set_action = *(void **)(*(s32 *)(hero + 0x14) + 0x3C);
                                set_action(hero, 1, 1, 0, 1);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
    if ((*(s32 *)(*(s32 *)(hero + 0x2F00) + 0x1A0) & pad_button_remap_for_player(4, *(s32 *)(hero + 0x2F10))) == 0) {
        if (game_settings.camera_modes[*(s32 *)(hero + 0x2F10)] != 0) {
            if (is_online_game == 1) {
                *(s32 *)(hero + 0x2F9C) = 5;
            } else {
                *(s32 *)(hero + 0x2F9C) = 0xA;
            }
        }
    }
}

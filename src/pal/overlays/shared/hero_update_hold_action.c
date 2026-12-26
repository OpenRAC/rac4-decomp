#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 timer_tick_pal(void *p);
extern void hero_cancel_weapon_action(void *);
extern s32 hero_hold_action_allowed(void *);
extern s32 hero_hold_button_is_down(u8 *arg0);
s32 hero_hold_action_countdown = 0;

// Reset the counter to 12 unless all three object checks pass.
void hero_update_hold_action(u8 *arg0) {
    if (hero_hold_button_is_down(arg0) != 0 && hero_hold_action_allowed(arg0) != 0 && (*(s32 *)(*(u8 **)(arg0 + 0x2F00) + 0x1A0) & 0x10) != 0) {
        timer_tick_pal(&hero_hold_action_countdown);
        if (hero_hold_action_countdown <= 0) {
            *(s16 *)(arg0 + 0x3BA) = 3;
            hero_cancel_weapon_action(arg0);
        }
    } else {
        hero_hold_action_countdown = 12;
    }
}

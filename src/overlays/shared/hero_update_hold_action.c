#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005BC980(void *p);
extern void func_L00_006B8970(void *);
extern s32 hero_hold_action_allowed(void *);
extern s32 hero_hold_button_is_down(u8 *arg0);
s32 hero_hold_action_countdown = 0;

// Runs the three checks on the object, then either counts `hero_hold_action_countdown` down through func_L00_005BC980 and flags the object, or sets the counter to 0xF.
void hero_update_hold_action(u8 *arg0) {
    if (hero_hold_button_is_down(arg0) != 0 && hero_hold_action_allowed(arg0) != 0 && (*(s32 *)(*(u8 **)(arg0 + 0x2F00) + 0x1A0) & 0x10) != 0) {
        func_L00_005BC980(&hero_hold_action_countdown);
        if (hero_hold_action_countdown <= 0) {
            *(s16 *)(arg0 + 0x3BA) = 3;
            func_L00_006B8970(arg0);
        }
    } else {
        hero_hold_action_countdown = 0xF;
    }
}

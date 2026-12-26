#include "common.h"
#include "names/levels.h"

extern void combat_bot_start_attack(void *object, s64 action);
extern s32 combat_bot_choose_attack(u8 *obj);
extern void moby_mover_turn_to_yaw(u8 *arg0, f32 x);

// Picks the action once if unset, runs the per-frame update, then performs the stored action.
void combat_bot_continue_attack(u8 *obj) {
    u8 *p = *(u8 **)(obj + 0xAC);

    if (*(s16 *)(p + 0x4D6) == -1) {
        *(s16 *)(p + 0x4D6) = combat_bot_choose_attack(obj);
    }
    moby_mover_turn_to_yaw(obj, *(f32 *)(obj + 0xF8));
    combat_bot_start_attack(obj, *(s16 *)(p + 0x4D6));
}

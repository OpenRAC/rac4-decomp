#include "common.h"
#include "names/pal/levels.h"

extern s32 combat_bot_choose_attack(void *);
extern void moby_mover_turn_to_yaw(void *, f32);
extern void combat_bot_start_attack(void *, s64);

/* Initialize the cached action, update the object, and dispatch the action. */
void combat_bot_continue_attack(u8 *object) {
    u8 *state = *(u8 **)(object + 0xAC);
    if (*(s16 *)(state + 0x4D6) == -1)
        *(s16 *)(state + 0x4D6) = combat_bot_choose_attack(object);
    moby_mover_turn_to_yaw(object, *(f32 *)(object + 0xF8));
    combat_bot_start_attack(object, *(s16 *)(state + 0x4D6));
}

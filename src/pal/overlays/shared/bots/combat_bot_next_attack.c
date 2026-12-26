#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void moby_release_attack_slot(s32);
extern void combat_bot_continue_attack(void *arg0);
extern s32 encounter_refund_reinforcement(u8 *object);

/* Sets two halfwords of the object's linked block, then calls three helpers on the object */
void combat_bot_next_attack(u8 *arg0) {
    u8 *temp_v1;

    temp_v1 = *(u8 **)(arg0 + 0xAC);
    *(s16 *)(temp_v1 + 0x4D4) = 50;
    *(s16 *)(temp_v1 + 0x4D6) = -1;
    moby_release_attack_slot((s32)arg0);
    encounter_refund_reinforcement(arg0);
    combat_bot_continue_attack(arg0);
}

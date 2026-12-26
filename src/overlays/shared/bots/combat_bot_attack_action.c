#include "common.h"
#include "names/levels.h"



s32 combat_bot_next_attack();


/* Action callback: on event 4 calls `combat_bot_next_attack`, which ends the attack. Returns 1. */
s32 combat_bot_attack_action(s32 ignored, s32 event) {
    if (event == 4) {
        combat_bot_next_attack();
    }
    return 1;
}

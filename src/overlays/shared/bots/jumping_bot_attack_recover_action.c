#include "common.h"
#include "names/levels.h"



void jumping_bot_enter_random_state(void *);


/* Action callback: on event 4 runs a handler on the moby; always returns 1. */
s32 jumping_bot_attack_recover_action(void *moby, s32 event) {
    if (event == 4) {
        jumping_bot_enter_random_state(moby);
    }
    return 1;
}

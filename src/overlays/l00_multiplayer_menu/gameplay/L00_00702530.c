#include "common.h"
#include "names/game.h"

void challenge_def_get(s32);                               /* extern */
s32 challenge_current_id_get();                                /* extern */

/* Passes the current challenge id to `challenge_def_get`. */
void func_L00_00702530(void) {
    challenge_def_get(challenge_current_id_get());
}

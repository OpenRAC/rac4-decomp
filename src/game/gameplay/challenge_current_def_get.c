/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 challenge_def_get(s32);
s32 challenge_current_id_get();

/* Looks up the record of the current challenge and discards the result. */
void challenge_current_def_get(void) {
    challenge_def_get(challenge_current_id_get());
}

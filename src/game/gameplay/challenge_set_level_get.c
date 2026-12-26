/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void *challenge_set_get(s32);

/* Returns the first word of a challenge set record, which is its level number. */
s32 challenge_set_level_get(s32 set_index) {
    return *(s32 *)challenge_set_get(set_index);
}

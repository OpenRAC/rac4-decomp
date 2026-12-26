#include "common.h"
#include "names/game.h"

extern void *challenge_set_get(s32 arg0);
s32 challenge_is_available(s32 arg0);

/* Returns 0 for a zero arg; else passes the pointer from `challenge_set_get` plus 0x20 to `challenge_is_available`. */
s32 challenge_set_is_available(s32 arg0) {
    if (arg0 == 0) {
        return 0;
    }
    return challenge_is_available((s32)((u8 *)challenge_set_get(arg0) + 0x20));
}

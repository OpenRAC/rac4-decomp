#include "common.h"
#include "names/game.h"

extern void *challenge_set_get(s32 arg0);
extern s32 level_get_challenge_set(s32 arg0);
// Look up the record for arg0 and return its word at +0x10 plus arg1.
s32 challenge_id_get(s32 arg0, s32 arg1) {
    return *(s32 *)((u8 *)challenge_set_get(level_get_challenge_set(arg0)) + 0x10) + arg1;
}

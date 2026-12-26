#include "common.h"
#include "names/game.h"

// Return the word at +0x2F14.
s32 hero_get_team(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 0x2F14);
}

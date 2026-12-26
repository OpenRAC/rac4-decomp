#include "common.h"
#include "names/game.h"

/* Returns the word at +0x28, probably a guber's team. */
s32 guber_type7_get_team(void *guber) {
    return *(s32 *)((u8 *)guber + 40);
}

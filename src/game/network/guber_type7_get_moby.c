#include "common.h"
#include "names/game.h"

/* Returns the word at +0x18, which in a type-7 guber is its moby. */
s32 guber_type7_get_moby(void *guber) {
    return *(s32 *)((u8 *)guber + 24);
}

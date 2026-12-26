#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 local_heroes_short[];

// Return the address of `local_heroes_short` plus arg0 times 0x31F0.
void *local_hero_get(s32 arg0) {
    return (arg0 * 0x31F0) + (char *)local_heroes_short;
}

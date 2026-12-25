#include "common.h"
#include "names/game.h"

extern s32 D_339500[];

// Return the address of D_339500 plus arg0 times 0x31F0.
void *local_hero_get(s32 arg0) {
    return (arg0 * 0x31F0) + (char *)D_339500;
}

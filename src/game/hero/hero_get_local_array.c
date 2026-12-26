#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 local_heroes_short[];

// Return the address of `local_heroes_short`.
void *hero_get_local_array(void) {
    return local_heroes_short;
}

#include "common.h"
#include "names/levels.h"

/* Returns the hero's player index byte at +0x2FEA. */
u8 hero_get_player_index(void *hero) {
    return *(u8 *)((u8 *)hero + 12266);
}

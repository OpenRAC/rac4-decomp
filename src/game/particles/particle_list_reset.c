#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 particle_first_free_index;
extern s32 D_002214E8;

extern s32 particle_live_count;

/* Empties the particle list: no last entry and both counters zero. */
void particle_list_reset(void) {
    particle_first_free_index = 0;
    D_002214E8 = -1;
    particle_live_count = 0;
}

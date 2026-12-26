#include "common.h"

#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void particle_update_falling_smoke(void);
extern void particle_update_gravity_fade(void);
extern u8 particle_update_table_short[];

// Installs two function pointers into the two callback slots of the `particle_update_table_short` block.
void transition_scene_install_particle_updates(void) {
    u8 *base = particle_update_table_short;

    *(void **)(base + 0x184) = particle_update_falling_smoke;
    *(void **)(base + 0x1FC) = particle_update_gravity_fade;
}

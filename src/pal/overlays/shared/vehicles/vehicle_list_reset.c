#include "overlay_table_00358FA0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 vehicle_list_level[7];
extern void fill_words(void *, s32, s32);

/* Reset the actor table and the seven companion slots. */
void vehicle_list_reset(void) {
    ActorEntry *entry;
    s32 i;

    D_002206C4 = 0;
    fill_words(vehicle_list_ntsc, 0, sizeof(vehicle_list_ntsc));
    entry = vehicle_list_ntsc;
    do {
        entry->id = -1;
        entry->f250 = 0;
        entry->f260 = 0;
        entry->f2B0 = 0;
        entry->f2B4 = 0;
        entry->f2B8 = 0;
        entry->f2BC = 0;
        entry->f328 = 0;
        entry->f32C = 0;
        entry->f2D8 = 0;
        entry->f2E8 = 40.0f;
        entry->f2EC = 40.0f;
        entry->f2F0 = 0;
        entry->f2DC = -1;
        entry->f2E4 = -1;
        entry->f2F8 = 0;
        entry->f300 = 0;
        entry->f304 = 0;
        entry->f2E6 = 0;
        entry->f310 = 0;
        entry->f314 = 0;
        entry++;
    } while ((s32)entry < (s32)(vehicle_list_ntsc + ACTOR_TABLE_CAPACITY));

    for (i = 6; i >= 0; i--) {
        vehicle_list_level[i] = 0;
    }
}

#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void point_light_flush_lists();                                  /* extern */
void point_light_collect_instances(s32);                           /* extern */

/* Flushes a point light slot's pending lists and rebuilds the list of instances it lights. */
void point_light_rebuild(s32 slot) {
    point_light_flush_lists();
    point_light_collect_instances(slot);
}

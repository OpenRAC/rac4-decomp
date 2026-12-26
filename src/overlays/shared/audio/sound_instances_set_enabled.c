#include "common.h"
#include "names/levels.h"

extern s32 D_0021F5B4;

/* Stores its argument in D_0021F5B4, which enables the update in `sound_instances_update`. */
void sound_instances_set_enabled(s32 enabled) {
    D_0021F5B4 = enabled;
}

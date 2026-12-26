#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 joint_modifier_slots_view[];
#define D_00354720 (D_00354720_[0])

/* Returns the address of entry index of the 64-entry table at `joint_modifier_slots` (0x50 bytes each), or
   null when out of range. */
void *joint_layer_get(u32 index) {
    void *entry;

    entry = NULL;
    if (index < 0x40U) {
        entry = (void *)((char *)&joint_modifier_slots + index * 0x50);
    }
    return entry;
}

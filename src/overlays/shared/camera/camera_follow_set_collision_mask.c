#include "actor_table.h"
#include "names/levels.h"

// Store a word parameter for the indexed actor (inactive objects only).
void camera_follow_set_collision_mask(s32 index, s32 value) {
    u8 *entry = ACTOR_ENTRY(index);
    u8 *object = ENTRY_OBJECT(entry);
    if (OBJECT_BUSY(object) == 0) {
        u8 *target = OBJECT_PARAMS(object);
        *(s32 *)(target + 0x258) = value;
    }
}

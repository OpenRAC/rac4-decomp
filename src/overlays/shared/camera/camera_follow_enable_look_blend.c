#include "actor_table.h"
#include "names/levels.h"

// Raise the +0x159 flag of the indexed actor (inactive objects only).
void camera_follow_enable_look_blend(s32 index) {
    u8 *entry = ACTOR_ENTRY(index);
    u8 *object = ENTRY_OBJECT(entry);
    if (OBJECT_BUSY(object) == 0) {
        u8 *field = OBJECT_PARAMS(object);
        field[0x159] = 1;
    }
}

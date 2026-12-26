/* cflags: -mno-split-addresses */
#include "l41_spawn.h"
#include "names/levels.h"

/* Empties the object's 16-entry member list by setting every entry to -1. */
void moby_group_clear_members(L41SpawnObject *object) {
    u32 slot;
    s32 i;

    i = 0xF;
    slot = (u32)&object->state->entries[15];
    do {
        *(s32 *)slot = -1;
        i -= 1;
        slot -= 4;
    } while (i >= 0);
}

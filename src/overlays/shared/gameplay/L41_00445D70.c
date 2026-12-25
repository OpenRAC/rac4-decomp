/* cflags: -mno-split-addresses */
#include "l41_spawn.h"

/* Empties the object's 16-entry member list by setting every entry to -1. */
void func_L41_00445D70(L41SpawnObject *object) {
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

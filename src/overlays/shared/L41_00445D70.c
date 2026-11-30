/* cflags: -mno-split-addresses */
#include "l41_spawn.h"

void func_L41_00445D70(L41SpawnObject *object) {
    u32 var_v0;
    s32 var_v1;

    var_v1 = 0xF;
    var_v0 = (u32)&object->state->entries[15];
    do {
        *(s32 *)var_v0 = -1;
        var_v1 -= 1;
        var_v0 -= 4;
    } while (var_v1 >= 0);
}

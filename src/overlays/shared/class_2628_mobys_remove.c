#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 class_2628_mobys_short[];

// Clears the first slot of a 64-entry table that holds arg0; returns 1 if found.
s32 class_2628_mobys_remove(s32 arg0) {
    s32 i;
    s32 ok = 0;

    for (i = 0; i < 0x40; i++) {
        if (class_2628_mobys_short[i] == arg0) {
            class_2628_mobys_short[i] = 0;
            ok = 1;
            break;
        }
    }
    return ok;
}

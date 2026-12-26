#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 class_2628_mobys[];

/* Clear the 64-entry table. */
void class_2628_mobys_clear(void) {
    s32 i;
    for (i = 0x3F; i >= 0; i--) {
        class_2628_mobys[i] = 0;
    }
}

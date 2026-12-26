/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_005CBF20(s32);

/* Calls func_L00_005CBF20 for each of the 8 point lights. */
void point_lights_remove_all(void) {
    s32 i;

    i = 0;
    do {
        func_L00_005CBF20(i);
        i += 1;
    } while (i < 8);
}

#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 vehicle_color_table[];

/* Returns the word at `index` in the table at `vehicle_color_table`, which vehicles use as their color
   value. */
s32 vehicle_color_get(s32 index) {
    return vehicle_color_table[index];
}

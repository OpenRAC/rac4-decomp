#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 autoaim_table[];

// Clear the 256-entry table.
void autoaim_table_clear(void) {
    s32 i;
    for (i = 0xFF; i >= 0; i--) {
        autoaim_table[i] = 0;
    }
}

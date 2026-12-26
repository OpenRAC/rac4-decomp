#include "common.h"
#include "names/pal/level_13.h"
#include "names/pal/levels.h"

extern s32 autoaim_table[];

/* PAL: from rac3-decomp's func_L39_0061C258 */
void autoaim_table_remove(s32 a0) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (autoaim_table[i] == 0) {
            autoaim_table[i] = a0;
            break;
        }
    }
}

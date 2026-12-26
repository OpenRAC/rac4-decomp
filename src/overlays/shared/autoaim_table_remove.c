#include "common.h"
#include "names/level_13.h"
#include "names/levels.h"

extern s32 autoaim_table[];

/* from rac3-decomp's func_L39_0061C258 */
void autoaim_table_remove(s32 a0) {
    s32 i = 0;
    if (autoaim_table[0] == 0) {
        autoaim_table[0] = a0;
        return;
    }
loop:
    i++;
    if (i >= 0x10)
        return;
    if (autoaim_table[i] != 0)
        goto loop;
    autoaim_table[i] = a0;
}

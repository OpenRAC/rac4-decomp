/* cflags: -O2 -G0 -Wuninitialized */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l05_dark_cathedral/L05_004F4E68.c, with the US names. */
#include "common.h"

#include "pal/l05_00363038.h"

void *func_L05_004F3198(s32 arg0) {
    s32 var_5;
    u8 **var_6;
    u8 *var_3;

    var_5 = 0;
    var_3 = D_00363038[0];
    var_6 = D_00363038;
loop_1:
    var_6 = (u8 **)((unsigned char *)(var_6) + (4));
    if (var_3 != NULL) {
        var_5 = var_5 + 1;
        if ((*(s32 *)((u8 *)(var_3) + (0x2EF0))) == arg0) {
            return var_3;
        }
        goto block_5;
    }
    var_5 = var_5 + 1;
block_5:
    var_3 = *var_6;
    if (var_5 >= 0xA) {
        return NULL;
    }
    goto loop_1;
}

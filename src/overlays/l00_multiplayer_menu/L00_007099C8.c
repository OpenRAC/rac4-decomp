/* cflags: -Wuninitialized */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/L00_0070D788.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

int D_00220A18 = 0;
int D_00220A1C = 0;

void func_L00_007099C8(s32 arg0) {
    if (D_00220A1C != 0) {
        *(s32 *)((u8 *)D_00220A1C + 0x19C) = arg0;
    }
    D_00220A1C = arg0;
    if (D_00220A18 == 0) {
        D_00220A18 = arg0;
    }
}

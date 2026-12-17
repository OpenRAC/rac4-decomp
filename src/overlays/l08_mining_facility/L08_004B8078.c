/* cflags:  */
/* C from the PAL source src/pal/overlays/l08_mining_facility/L08_004B9C08.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

s32 func_00473A88(s32, s32, s32);           /* extern */
extern s32 D_L08_00222694;

s32 func_L08_004B8078(void *arg0) {
    s32 *var_16;
    s32 temp_2;
    s32 temp_4;
    s32 var_17;

    var_17 = 5;
    var_16 = (s32 *)((*(s32 *)((u8 *)(arg0) + (0xAC))) + 0x10);
    do {
        temp_4 = *var_16 << 8;
        var_16 = (s32 *)((unsigned char *)(var_16) + (4));
        var_17 = var_17 - 1;
        temp_2 = func_00473A88(D_L08_00222694 + temp_4, 2, -1);
    } while (var_17 >= 0);
    return temp_2;
}

/* cflags: */
/* C from the PAL source src/pal/overlays/shared/L02_004050F8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern s32 D_0021E6F4;
extern s32 D_0021E6F8;

s32 func_L02_004046B8(void *arg0) {
    void *temp_a0;

    temp_a0 = (*(void **)((s8 *)(arg0) + (0xAC)));
    if ((D_0021E6F4 == 0) && (D_0021E6F8 == 1) && ((*(s32 *)((s8 *)(temp_a0) + (0x58))) == 0x1F7)) {
        return 1;
    }
    return (*(s32 *)((s8 *)(temp_a0) + (4))) >= (*(s32 *)((s8 *)(temp_a0) + (0x54)));
}

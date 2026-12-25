/* cflags: */
/* C from the PAL source src/pal/overlays/shared/L02_004050F8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern s32 D_0021E6F4;
extern s32 D_0021E6F8;

/* Returns 1 when the count at +4 of the moby's pvars has reached the one at +0x54. Also returns
   1 while D_0021E6F4 is 0, D_0021E6F8 is 1 and +0x58 of the pvars is 0x1F7. */
s32 func_L02_004046B8(void *moby) {
    void *vars;

    vars = (*(void **)((s8 *)(moby) + (0xAC)));
    if ((D_0021E6F4 == 0) && (D_0021E6F8 == 1) && ((*(s32 *)((s8 *)(vars) + (0x58))) == 0x1F7)) {
        return 1;
    }
    return (*(s32 *)((s8 *)(vars) + (4))) >= (*(s32 *)((s8 *)(vars) + (0x54)));
}

#include "common.h"
#include "names/levels.h"

extern void func_L00_00607960(void *);

/* Frees the four glow rings in the vars of the moby and sets the byte at +0x30 to 0xFF if the
   word at vars +0x38 is positive, otherwise to 0x40. */
void moby_free_glow_rings(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;
    s32 *glow = (s32 *)(vars + 0x20);
    for (i = 3; i >= 0; i--) {
        if (*glow != 0) {
            func_L00_00607960((void *)*glow);
            *glow = 0;
        }
        glow++;
    }
    moby[0x30] = (*(s32 *)(vars + 0x38) > 0) ? 0xFF : 0x40;
}

#include "common.h"
extern s32 func_L01_0045B378(void *);
/* Returns whether the flag at pvars +0x614 is clear, +0x46C is -1, the attack type is not 3 and
   moby byte +0x67 is not 5. */
s32 func_L01_0045B3A0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    if (pvars[0x614] != 0) return 0;
    if (*(s32 *)(pvars + 0x46C) != -1) return 0;
    if (func_L01_0045B378(moby) == 3) return 0;
    return moby[0x67] != 5;
}

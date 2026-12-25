#include "common.h"
typedef struct { s32 a; s32 pad[7]; } Type1;
extern Type1 D_00396BD0[];
extern void func_L05_00491000(void *);
extern void func_L05_004910E0(void *, s32);
/* Sets up a pack leader: clears the link pool, sets a flag and spawns its followers by one of
   two routines. Returns 1. */
s32 func_L05_00490F70(void *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;
    *(u16 *)(vars + 0xEA) = 7;
    *(s32 *)(vars + 0x268) = 0;
    for (i = 99; i >= 0; i--) D_00396BD0[i].a = 0;
    *(u16 *)(moby + 0x34) |= 4;
    if (*(u8 *)(vars + 0x1A8) && *(u8 *)(vars + 0x1A9)) func_L05_00491000(moby);
    else func_L05_004910E0(moby, 1);
    return 1;
}

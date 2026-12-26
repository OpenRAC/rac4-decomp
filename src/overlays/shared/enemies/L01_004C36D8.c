#include "common.h"
#include "names/levels.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
extern void moby_unit_enable(u8 *object);

/* Saves the moby's position to pvar 0x4C0, calls `moby_unit_enable` and sets the pvar words 0x334
   to 0 and 0x33C to 3. */
void func_L01_004C36D8(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0xAC);
    *(Quadword *)(pvars + 0x4C0) = *(const Quadword *)(moby + 0x10);
    moby_unit_enable(moby);
    *(s32 *)(pvars + 0x334) = 0;
    *(s32 *)(pvars + 0x33C) = 3;
}

#include "common.h"
#include "names/levels.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
extern s32 func_L01_0045C038(const u8 *object);

/* Returns the position to aim at: pvars +0x5B0 in state 0x15 when func_L01_0045C038 holds, else
   +0x310 if there is a target at +0x320, else +0x5D0. */
Quadword turret_get_aim_position(const u8 *moby)
{
    const u8 *pvars = *(const u8 *const *)(moby + 0xAC);
    if (func_L01_0045C038(moby) != 0 && moby[0x20] == 0x15)
        return *(const Quadword *)(pvars + 0x5B0);
    if (*(const s32 *)(pvars + 0x320) != 0)
        return *(const Quadword *)(pvars + 0x310);
    return *(const Quadword *)(pvars + 0x5D0);
}

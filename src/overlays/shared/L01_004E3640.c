#include "common.h"

s32 func_L01_0056E6F0(void *object);
void func_L01_005A1B38(void *object);

/* If the byte at pvars+0x458 is set, stores func_L01_0056E6F0's result at pvars+0x340, then
   calls func_L01_005A1B38. */
void func_L01_004E3640(void *moby)
{
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);

    if (vars[0x458] != 0) {
        *(s32 *)(vars + 0x340) = func_L01_0056E6F0(moby);
    }

    func_L01_005A1B38(moby);
}

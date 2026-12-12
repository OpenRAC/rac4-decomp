/* cflags: -G16 */
#include "pal/object_effect_0056F370.h"

extern void func_0042F208(void *, s32);

void func_L00_0056F370(u8 *moby)
{
    if (moby) {
        startObjectEffect(moby);
        func_0042F208(moby, 1);
        finishObjectEffect(moby);
    }
}

/* cflags: -G16 */
#include "pal/object_effect_0056F370.h"

extern void func_0042F208(void *, s32);

/* Start the effect and switch the object to its next state. */
void func_0042FA88(u8 *moby)
{
    if (moby) {
        startObjectEffect(moby);
        func_0042F208(moby, 1);
        finishObjectEffect(moby);
    }
}

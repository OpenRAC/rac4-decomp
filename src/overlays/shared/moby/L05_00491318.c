#include "common.h"

extern void func_L05_00491D78(u8 *object);

/* Advances the object's age counter and runs the follow-up update. */
void func_L05_00491318(u8 *moby)
{
    *(u16 *)(moby + 0x6A) += 1;
    func_L05_00491D78(moby);
}

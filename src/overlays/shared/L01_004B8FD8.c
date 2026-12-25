#include "common.h"
extern void func_L01_004B6BA8(void);
extern void func_L01_00550790(s32 *, void *, void *, void *, s32, s32, s32);
extern s32 D_00222B20;
/* Calls func_L01_004B6BA8, then, when the pvar byte at 0x60D is 0, passes D_00222B20 with the
   moby's position and rotation to func_L01_00550790. */
void func_L01_004B8FD8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    func_L01_004B6BA8();
    if (pvars[0x60D] == 0) {
        func_L01_00550790(&D_00222B20, moby, moby + 0x10, moby + 0xF0, 0, 0, 0);
    }
}

#include "common.h"

extern s32 D_1711A8[];
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_L05_004F3EC8(u8 *);

/* Sets up the moby with the value at vars+0x14 at 0, and picks state 5 or 1 depending on whether
   the current level matches vars+0x0C. */
void func_L05_004F3E38(u8 *moby)
{
    u8 *vars;

    *(u8 *)(moby + 0x30) = 0xFF;
    *(u16 *)(moby + 0x34) |= 0x100;
    vars = *(u8 **)(moby + 0xAC);
    *(u16 *)(moby + 0x32) = 0xC4;
    *(s32 *)(vars + 0x14) = 0;
    *(u8 *)(vars + 0x11) = 1;
    func_L05_004F3EC8(moby);
    if (D_1711A8[0] != *(s32 *)(vars + 0xC)) {
        func_L01_00591BD8(moby, 5, -1);
        return;
    }
    func_L01_00591BD8(moby, 1, -1);
}

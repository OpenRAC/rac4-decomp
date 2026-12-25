#include "common.h"
#include "names/levels.h"
s32 hover_ship_animate_parts(void);
s32 D_00221770 = 0;
void func_L01_006B1D68(s32, void *, s32, void *);
/* Updates the hover ship's moving parts and calls func_L01_006B1D68 with its vehicle and moby. */
void func_L05_00465158(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 vehicle = *(s32 *)(vars + 0x170);
    hover_ship_animate_parts();
    func_L01_006B1D68(vehicle, moby, 4, &D_00221770);
}

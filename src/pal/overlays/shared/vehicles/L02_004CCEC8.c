#include "common.h"
#include "names/pal/game.h"

extern void func_L02_004C6950(void *, void *);
extern void hero_set_anim(s32, s32, s32, s32, f32);
extern void func_004E2EF0(s32, s32, void *);
extern void func_00474368(void *, s32, s32);

// Calls func_L02_004C6950(moby, vars), then `hero_set_anim` on the +0x2B8 word of the object at
// vars + 0x170 with 0x24 and 8.0, sets the float at vars + 0x1F8 to 1.0, and calls
// func_004E2EF0(2, 0, moby) and func_00474368(moby, 4, -1).
void func_L02_004CCEC8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 driver = *(s32 *)(*(u8 **)(pvars + 0x170) + 0x2B8);

    func_L02_004C6950(moby, pvars);
    hero_set_anim(driver, 0x24, 0, 0, 8.0f);
    *(f32 *)(pvars + 0x1F8) = 1.0f;
    func_004E2EF0(2, 0, moby);
    func_00474368(moby, 4, -1);
}

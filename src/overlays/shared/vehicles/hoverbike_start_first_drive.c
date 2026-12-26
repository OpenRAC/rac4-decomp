#include "common.h"
#include "names/levels.h"

extern void func_004C4D88(void *, void *);
extern void func_00638BF8(s32, s32, s32, s32, f32);
extern void func_005D7540(s32, s32, void *);
extern void func_00544188(void *, s32, s32);

/* Runs a one-time change on the vehicle moby: calls a helper with its pvars and another with its
   driver, sets the value at +0x1F8 to 1, and moves it to state 4. */
void hoverbike_start_first_drive(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 driver = *(s32 *)(*(u8 **)(pvars + 0x170) + 0x2B8);

    func_004C4D88(moby, pvars);
    func_00638BF8(driver, 0x24, 0, 0, 10.0f);
    *(f32 *)(pvars + 0x1F8) = 1.0f;
    func_005D7540(2, 0, moby);
    func_00544188(moby, 4, -1);
}

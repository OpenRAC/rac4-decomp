#include "common.h"
#include "names/pal/levels.h"

extern void func_00474368(void *, s32, s32);

// When the linked word at +0x10 is positive, calls func_00474368(moby, 2, -1), sets bit 0 of +0xBE
// and stores that word * 50.0 in the halfword at +0xC; otherwise calls func_00474368(moby, 1, -1).
void weapon_pickup_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (*(s32 *)(vars + 0x10) > 0) {
        u8 flags;
        func_00474368(moby, 2, -1);
        flags = moby[0xBE];
        if ((flags ^ 1) & 1) {
            moby[0xBE] = flags | 1;
        }
        *(s16 *)(vars + 0xC) = (f32)*(s32 *)(vars + 0x10) * 50.0f;
    } else {
        func_00474368(moby, 1, -1);
    }
}

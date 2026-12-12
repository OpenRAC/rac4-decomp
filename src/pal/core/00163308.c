/* cflags: -G16 */
#include "common.h"

s32 D_0021E160[3] = {0};
extern u8 D_0021DC98[];
extern u8 D_0021DCA0[3];

/* Clear expired slots and decrement the cooldown for unblocked slots. */
void func_00163308(void)
{
    u8 *blocked = D_0021DC98;
    s32 slot;
    for (slot = 0; slot < 3; slot++) {
        if (D_0021E160[slot] == 1 && *(u8 *)((u32)slot + (u32)blocked) == 0) {
            if (D_0021DCA0[slot] == 0) {
                D_0021E160[slot] = 0;
            } else {
                D_0021DCA0[slot]--;
            }
        }
    }
}

/* A slot is available when it is unblocked and any active cooldown has expired. */
s32 func_00163298(s32 slot)
{
    if (D_0021E160[slot] == 1) {
        if (D_0021DC98[slot] == 0 && D_0021DCA0[slot] == 0) {
            return 1;
        }
        return 0;
    }
    if (D_0021DC98[slot] == 0) {
        return 1;
    }
    return 0;
}

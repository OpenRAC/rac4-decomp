/* cflags: -G16 */
#include "common.h"

s32 D_0021E0D8[3] = {0};
extern u8 D_0021DC18[];
extern u8 D_0021DC20[3];

/* Clear expired slots and decrement the cooldown for unblocked slots. */
void func_00163300(void)
{
    u8 *blocked = D_0021DC18;
    s32 slot;
    for (slot = 0; slot < 3; slot++) {
        if (D_0021E0D8[slot] == 1 && *(u8 *)((u32)slot + (u32)blocked) == 0) {
            if (D_0021DC20[slot] == 0) {
                D_0021E0D8[slot] = 0;
            } else {
                D_0021DC20[slot]--;
            }
        }
    }
}

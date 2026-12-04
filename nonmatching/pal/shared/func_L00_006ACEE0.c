/* cflags: -O2 -G8 -mno-split-addresses */
/* PAL SCES_532.85. BYTES 57/136 (20 words). The loop branch and pointer allocation differ. Symbol bindings were checked in level 00 and vary across levels.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_006ACEE0 nonmatching/pal/shared/func_L00_006ACEE0.c --diff
 */
#include "common.h"
extern s32 D_0021E734;
extern u32 D_0022256C;
extern u32 D_002449C0[];

// Stores a value at the supplied index or reuses the last matching or empty slot.
void func_L00_006ACEE0(u32 value, s32 slot)
{
    u32 *entry;
    s32 active = D_0021E734;

    if (active != 1) return;
    if (value <= D_0022256C) active = 0;
    if (active && slot == -1) return;

    if (slot == -1) {
        s32 index = 255;
        entry = D_002449C0 + 255;
        for (;;) {
            u32 *current;
            if (index < 0) return;
            current = entry;
            if (*current == 0 || *current == value) {
                *entry = value;
                return;
            }
            entry = (u32 *)((u32)current - sizeof(u32));
            --index;
        }
    }
    D_002449C0[slot] = value;
}

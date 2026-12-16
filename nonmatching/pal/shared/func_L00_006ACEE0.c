/* cflags: -O1 -G8 -fschedule-insns -fschedule-insns2 */
/* PAL SCES_532.85 near miss. BYTES 6/136 (6 words differ).
 * First differing words at +0x0, +0x4, +0xC, +0x18.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_006ACEE0 nonmatching/pal/shared/func_L00_006ACEE0.c --diff
 */
#include "common.h"

extern s32 D_0021E734;
extern u32 D_0022256C;
extern u32 D_002449C0[];

void func_L00_006ACEE0(u32 value, s32 slot)
{
    s32 i;
    u32 *p, *current;
    s32 active = D_0021E734;

    if (active != 1) return;
    if (value <= D_0022256C) active = 0;
    if (active && slot == -1) return;

    if (slot == -1) {
        i = 255;
        p = D_002449C0 + i;
        goto check;
        for (;;) {
            p = current - 1;
            --i;
check:
            current = p;
            if (i < 0) return;
            if (!*current || *current == value) {
                *p = value;
                return;
            }
        }
    }
    D_002449C0[slot] = value;
}

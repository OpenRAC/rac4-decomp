/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 18/192 (13 words differ).
 * First differing words at +0x10, +0x14, +0x1C, +0x24.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00605FB8 nonmatching/pal/shared/func_L00_00605FB8.c --diff
 */
#include "vu0.h"
typedef struct {
    u16 id;
    u16 flags;
    u8 pad[28];
} Entry;
typedef struct {
    u8 pad[0x3014];
    s32 count;
    Entry *entries;
    u8 gap[0x30];
    s32 state;
} Context;
extern Context *D_L00_00222650;
extern vu0_q D_L00_00245540[4];
extern void func_L00_006043E8(void);
s32 func_L00_00605FB8(void) {
    s32 i, changed;
    vu0_q axis[1];
    axis[0] = vu0_rotated_axis();
    D_L00_00245540[3] = axis[0];
    D_L00_00245540[2] = 0;
    D_L00_00245540[1] = axis[0];
    D_L00_00245540[0] = 0;
    if (D_L00_00222650) {
        *(s32 *)((u8 *)D_L00_00222650 + 0x304C) = 0;
        changed = 0;
        for (i = 0; i < D_L00_00222650->count; i++) {
            Entry *entry = &D_L00_00222650->entries[i];
            if ((((u8 *)entry)[2] ^ 1) & 1) {
                *(u16 *)((u8 *)entry + 2) |= 1;
                changed = 1;
            }
        }
        if (!changed)
            return 1;
        func_L00_006043E8();
    }
    return 1;
}

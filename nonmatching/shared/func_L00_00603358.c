/* cflags: -mvu0-use-vf0-vf2 -mno-split-addresses */
/*
 * SIZE ours 168 / disc 192. The transform initialization and entry loop omit the scratch-vector store and schedule the table accesses differently.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00603358 nonmatching/shared/func_L00_00603358.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u16 f0;
    u16 flags;
    u8 pad4[0x1C];
} Entry;

typedef struct {
    u8 pad0[0x3014];
    s32 count;
    Entry *entries;
    u8 pad301C[0x30];
    s32 f304C;
} Type1;

extern vu0_q D_00245440[];
extern Type1 *D_00222550;
extern void func_L00_00601788(void);

/* Reset the transform and enable disabled entries. */
s32 func_L00_00603358(void) {
    vu0_q unit;
    s32 i;
    s32 changed = 0;
    __asm__("vmr32.xyzw %0, $vf0" : "=j"(unit));
    D_00245440[0] = 0;
    D_00245440[1] = unit;
    D_00245440[2] = 0;
    D_00245440[3] = unit;
    if (D_00222550 != NULL) {
        D_00222550->f304C = 0;
        for (i = 0; i < D_00222550->count; ++i) {
            if (!(D_00222550->entries[i].flags & 1)) {
                D_00222550->entries[i].flags |= 1;
                changed = 1;
            }
        }
        if (changed) {
            func_L00_00601788();
        }
    }
    return 1;
}


/* cflags: -mno-split-addresses */
/*
 * SIZE ours 376 / disc 392. The selection loop and alignment operations allocate registers differently.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00707A98 nonmatching/l00_multiplayer_menu/func_L00_00707A98.c --diff
 */
#include "common.h"

extern u8 *D_0023FFB8, *D_0021DFE8;
extern s32 *D_0021DDA4;
extern s32 D_00172160[];
extern u8 *D_001EFBF0[], *D_001EFC18[];
extern s32 D_004B4A80[];
extern u32 *D_004D6F10[], *D_004D6F68[];
u8 *D_002209C0 = 0;

extern s32 func_00469C40(const void *, void *);

/* Consume the selected assets into the output buffer, aligning each allocation. */
void func_L00_00707A98(void) {
    u8 *output = D_0023FFB8;
    s32 i;

    for (i = 0; i < 10; ++i) {
        u8 owner = D_0021DFE8[0x104 + i];
        u8 index = D_0021DFE8[0xF0 + i];
        u32 *entry = NULL;
        if (owner == D_00172160[4] && *D_0021DDA4 == 1) {
            if (D_004B4A80[index] != 0x251C) {
                entry = D_004D6F10[index];
                D_004D6F10[index] = NULL;
            }
        } else if (owner != 0xFF) {
            entry = D_004D6F68[index];
            D_004D6F68[index] = NULL;
        }
        if (entry == NULL) {
            D_001EFBF0[i] = NULL;
            D_001EFC18[i] = NULL;
        } else {
            s32 length = func_00469C40(D_002209C0 + entry[1], output);
            D_001EFBF0[i] = output;
            output = (u8 *)(((u32)output + length + 63) & ~63U);
            length = func_00469C40(D_002209C0 + entry[3], output);
            D_001EFC18[i] = output;
            output = (u8 *)(((u32)output + length + 63) & ~63U);
        }
    }
}


/* cflags: -mno-split-addresses */
/*
 * SIZE ours 292 / disc 308. Weighting-table base reuse, the nine-entry loop, and branch scheduling differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_006A9338 nonmatching/shared/func_L00_006A9338.c --diff
 */
#include "common.h"

extern u8 *D_0021DFE8;
extern s8 *D_0021DFF0;
extern s32 *D_0021DDA4;
extern s32 D_0021DE10;
extern u8 D_00172160[];
s32 D_0021DF60 = 0;

/* Select a frame rate from the current settings and weighting table. */
void func_L00_006A9338(void) {
    u8 *settings = D_0021DFE8;
    s16 *table = (s16 *)(D_00172160 + 0x160A);
    s32 count = settings[0x1A8];
    s32 mode = settings[0x1A9];
    s32 cost = count * table[1] + table[29 + mode];
    s8 *flags;
    s32 stage;
    s32 common;
    s32 i;

    if (mode == 0) {
        cost += count * table[2];
    }
    flags = D_0021DFF0;
    stage = D_0021DE10;
    common = *(s32 *)(flags + 0x3C) & 1;
    for (i = 0; i < 9; ++i) {
        if (common) {
            cost += table[4 + i];
        }
    }
    if (flags[2]) cost += table[13];
    if (flags[0]) cost += table[14];
    if (flags[1]) cost += table[15];
    if (flags[3]) cost += table[16];
    if ((u32)(stage - 41) < 19) {
        cost += table[17 + stage - 40];
    }
    D_0021DF60 = (cost > table[0] || *D_0021DDA4 >= 2) ? 30 : 60;
}


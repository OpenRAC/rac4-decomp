/*
 * SIZE ours 232 / disc 252. Group indexing, accumulator register allocation and loop scheduling differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0073CD78 nonmatching/l00_multiplayer_menu/func_L00_0073CD78.c --diff
 */
#include "common.h"

extern s32 func_0011A518(void *, s32, s32);
typedef struct { s32 entries[20]; s32 count; s32 pad[4]; } Group;
typedef struct { u8 active; u8 pad[15]; } Entry;
extern Group D_001E0DA0[];
extern Entry D_001E1188[];
extern f32 D_001E14D0[];
extern s32 D_003D3B60[];

/* Accumulates the fractional contributions of active entries in each group. */
void func_L00_0073CD78(void) {
    f32 totals[10];
    s32 i;
    func_0011A518(totals, 0, sizeof(totals));
    for (i = 0; i < 10; i++) {
        s32 left = D_001E0DA0[i].count;
        if (left > 0) {
            s32 *entry = D_001E0DA0[i].entries;
            do {
                s32 index = *entry++;
                if (D_001E1188[index].active != 0) {
                    f32 value = D_001E14D0[index];
                    totals[i] += value - (s32)value;
                }
            } while (--left != 0);
        }
        D_003D3B60[i] = (s32)totals[i];
    }
}

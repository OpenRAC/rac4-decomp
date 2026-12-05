/* cflags: @ee296 -O2 -G8 -fno-optimize-sibling-calls -mno-split-addresses */
/* Not matching yet. BYTES 51/128 (21 words differ).
 * Differing instruction offsets include 0x0, 0x4, 0x20, 0x24 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_007161B8 nonmatching/pal/l00_multiplayer_menu/func_L00_007161B8.c --diff
 */
#include "common.h"

extern s32 D_L00_00220CE8;
extern s32 D_L00_00220CEC[];
extern s32 D_L00_00220CF8;
extern s32 D_L00_0022228C[];
extern s32 D_L00_00222FE8[];
extern u8 D_00240000[];

extern void func_004E8758(u32 mask);
extern s32 func_00138D70(s32);
extern void func_004E8560(void);

/* Opens the menu heap from the level header when the anchor is still unset. */
void func_L00_007161B8(void) {
    u8 *base;
    u32 addend;
    u32 begin;

    if (D_L00_00220CE8 == 0) {
        func_004E8758(1);
        func_00138D70(0);
        base = D_00240000;
        addend = 0x80000;
        D_L00_0022228C[0] += 1;
        begin = *(u32 *)(base + 0xC) + addend;
        D_L00_00220CEC[0] = begin + 0x40000;
        D_L00_00220CF8 = *(u32 *)(base + 0x10) + addend;
        D_L00_00222FE8[0] = addend;
        D_L00_00220CE8 = begin;
        func_004E8560();
    }
}

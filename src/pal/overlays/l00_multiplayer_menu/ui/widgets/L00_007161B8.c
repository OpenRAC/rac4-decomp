#include "common.h"
#include "names/pal/core.h"

s32 D_L00_00220CE8 = 0;
extern s32 D_L00_00220CEC;
s32 D_L00_00220CF8 = 0;
extern s32 D_L00_0022228C;
extern s32 D_L00_00222FE8;
extern u8 D_00240000[];

extern void func_004E8758(u32 mask);
extern s32 sce_gs_sync_v(s32);
extern void func_004E8560(void);

/* Opens the menu heap from the level header when the anchor is still unset. */
void func_L00_007161B8(void) {
    u8 *base;
    u32 addend;
    u32 begin;

    if (D_L00_00220CE8 == 0) {
        func_004E8758(1);
        sce_gs_sync_v(0);
        base = D_00240000;
        addend = 0x80000;
        D_L00_0022228C += 1;
        begin = *(u32 *)(base + 0xC) + addend;
        D_L00_00220CEC = begin + 0x40000;
        D_L00_00220CF8 = *(u32 *)(base + 0x10) + addend;
        D_L00_00222FE8 = addend;
        D_L00_00220CE8 = begin;
        func_004E8560();
    }
}

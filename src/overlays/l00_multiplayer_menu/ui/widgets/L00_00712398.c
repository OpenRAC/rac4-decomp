#include "common.h"
#include "names/core.h"

s32 D_L00_00220C28 = 0;
extern s32 D_L00_00220C2C;
s32 D_L00_00220C38 = 0;
extern s32 D_L00_0022218C;
extern s32 D_L00_00222EE8;
extern u8 D_0023FF00[];

extern void func_004E7830(u32 mask);
extern s32 sce_gs_sync_v(s32);
extern void func_004E7638(void);

/* Opens the menu heap from the level header when the anchor is still unset. */
void func_L00_00712398(void) {
    u8 *base;
    u32 addend;
    u32 begin;

    if (D_L00_00220C28 == 0) {
        func_004E7830(1);
        sce_gs_sync_v(0);
        base = D_0023FF00;
        addend = 0x80000;
        D_L00_0022218C += 1;
        begin = *(u32 *)(base + 0xC) + addend;
        D_L00_00220C2C = begin + 0x40000;
        D_L00_00220C38 = *(u32 *)(base + 0x10) + addend;
        D_L00_00222EE8 = addend;
        D_L00_00220C28 = begin;
        func_004E7638();
    }
}

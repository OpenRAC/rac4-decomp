/* cflags: */
/* C from the PAL source src/pal/game/004639F8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    char pad0[0x2D];
    u8 f2D;
} Type1;

extern u8 D_00243750[];
extern s16 D_00243470[];
extern s16 D_00243650[];
extern Type1 *D_00242C00[];
extern s32 D_002469F0[];
extern s32 D_002213F8;
extern s32 D_002213FC;

extern void func_00488BC8(s32, s32);
extern void func_00462E80(Type1 *, s32, s32, s32);

/* Registers id in the slot tables: without an object in the secondary list, with one in the primary list, then sets it up. */
void func_004631B8(Type1 *a0, s32 a1, s32 a2, s32 id)
{
    if (a0 == 0) {
        func_00488BC8(id, 1);
        D_00243750[id] = D_002213FC;
        D_00243650[D_002213FC] = id;
        D_002213FC++;
    } else {
        D_00243470[D_002213F8] = id;
        D_00243750[id] = D_002213F8;
        D_00242C00[D_002213F8] = a0;
        D_002469F0[D_002213F8] = a0->f2D << 10;
        if (a0->f2D == 0xFF) {
            D_002469F0[D_002213F8] = 0x100000;
        }
        func_00462E80(a0, a1, a2, id);
        func_00488BC8(id, 0);
        D_002213F8++;
    }
}

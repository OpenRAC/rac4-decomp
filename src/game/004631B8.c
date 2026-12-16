/* cflags: */
/* C from the PAL source src/pal/game/004639F8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    char pad0[0x2D];
    u8 f2D;
} Type1;

extern u8 D_00243850[];
extern s16 D_00243570[];
extern s16 D_00243750[];
extern Type1 *D_00242D00[];
extern s32 D_00246AF0[];
extern s32 D_002214F8;
extern s32 D_002214FC;

extern void func_00489680(s32, s32);
extern void func_004636C0(Type1 *, s32, s32, s32);

/* Registers id in the slot tables: without an object in the secondary list, with one in the primary list, then sets it up. */
void func_004631B8(Type1 *a0, s32 a1, s32 a2, s32 id)
{
    if (a0 == 0) {
        func_00489680(id, 1);
        D_00243850[id] = D_002214FC;
        D_00243750[D_002214FC] = id;
        D_002214FC++;
    } else {
        D_00243570[D_002214F8] = id;
        D_00243850[id] = D_002214F8;
        D_00242D00[D_002214F8] = a0;
        D_00246AF0[D_002214F8] = a0->f2D << 10;
        if (a0->f2D == 0xFF) {
            D_00246AF0[D_002214F8] = 0x100000;
        }
        func_004636C0(a0, a1, a2, id);
        func_00489680(id, 0);
        D_002214F8++;
    }
}

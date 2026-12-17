/* cflags: */
/* C from the PAL source src/pal/game/00464E28.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct State {
    s32 count;
    s32 a[40];
    s32 b[40];
    s32 c[40];
    s32 d[40];
    s32 e[40];
} State;

extern State D_00266760;
extern u8 D_00243750[];
extern s16 D_00243470[];
extern s16 D_00243650[];
extern s32 D_00242C00[];
extern s32 D_002469F0[];
extern s32 D_002213F8;
extern s32 D_002213FC;
extern s32 D_00221400;
extern s32 D_0021DA34;

void func_004645E8(void)
{
    s32 *pc;
    s32 *pd;
    s32 id;
    s32 a;
    s32 b;
    s32 c;
    u8 value;

    if (D_00266760.count == 0) {
        return;
    }
    D_00266760.count--;
    id = D_00266760.a[D_00266760.count];
    value = D_00243750[id];
    if (D_00243470[value] == id) {
        D_002213F8--;
        D_00243750[id] = 0xFF;
        D_00243470[D_002213F8] = -1;
        D_00242C00[D_002213F8] = 0;
    } else if (D_00243650[value] == id) {
        D_00243750[id] = 0xFF;
        D_002213FC--;
        D_00243650[D_002213FC] = -1;
    }
    pd = &D_00266760.d[D_00266760.count];
    pc = &D_00266760.c[D_00266760.count];
    a = D_00266760.a[D_00266760.count];
    b = *pd;
    c = *pc;
    D_00266760.a[D_00266760.count] = 0;
    D_00243750[a] = 0xFF;
    D_002469F0[D_002213F8] = 0;
    D_00266760.b[D_00266760.count] = 0;
    D_00221400 = c;
    D_0021DA34 = b;
    D_00266760.c[D_00266760.count] = 0;
    D_00266760.d[D_00266760.count] = 0;
    D_00266760.e[D_00266760.count] = 0;
}

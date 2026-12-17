/* cflags: */
/* C from the PAL source src/pal/game/00466458.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct State {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0x19C];
    s32 x1B0;
} State;

extern State D_00171948;
extern s32 D_0021DAE4;
extern u8 D_002213E0;
extern u8 D_002213E8;
s32 D_0021F158 = 0;
s32 D_0021F15C = 0;
s32 D_0021F160 = 0;
s32 D_0021F164 = 0;
s32 D_0021F168 = 0;
s32 D_0021F16C = 0;

extern void func_00465F18(void);
extern s32 func_00465AB0(s32 a);

// Switch on the request mode (1 to 7): records the arguments in D_0021F158..D_0021F16C, clears the state in D_00171948 and updates the flags in D_0021DAE4.
s32 func_00465C10(s32 mode, s32 a, s32 b, s32 c) {
    s32 r;
    s32 f;
    s32 m1;
    s32 m2;
    s32 m3;

    r = 0;
    switch (mode) {
    case 1:
    case 2:
        D_0021F16C = a;
        D_0021F158 = b;
        D_0021F15C = c;
        D_00171948.x1B0 = 0;
        D_0021F160 = 0;
        D_0021F164 = 0;
        D_0021F168 = 0;
        D_002213E8 = 0;
        D_002213E0 = 0;
        func_00465F18();
        D_00171948.x10 = 0;
        D_0021DAE4 &= ~4;
        D_0021DAE4 |= 2;
        D_0021DAE4 &= ~0x10;
        D_0021DAE4 &= ~0x4000;
        if (mode == 2) {
            D_0021DAE4 |= 0x4000;
        }
        break;
    case 3:
        D_0021F164 = c;
        D_00171948.x1B0 = 0;
        D_00171948.x10 = 0;
        D_0021F160 = b;
        D_0021F16C = a;
        D_0021F158 = 0;
        D_0021F15C = 0;
        D_0021F168 = 0;
        D_002213E8 = 0;
        func_00465F18();
        D_002213E0 = 1;
        D_0021DAE4 |= 4;
        D_0021DAE4 &= ~2;
        D_0021DAE4 &= ~0x10;
        D_0021DAE4 &= ~0x4000;
        break;
    case 4:
        r = func_00465AB0(a);
        if (r != 0) {
            D_0021F168 = c;
            D_0021DAE4 |= 0x10;
            D_0021DAE4 &= ~4;
            D_0021DAE4 &= ~2;
            D_00171948.x1B0 = 0;
            D_00171948.x10 = 0;
            D_0021F158 = 0;
            D_0021F15C = 0;
            D_0021F160 = 0;
            D_0021F164 = 0;
            D_002213E8 = 0;
            D_002213E0 = 0;
            func_00465F18();
        }
        break;
    case 6:
        D_00171948.x1B0 = 0;
        D_0021DAE4 |= 0x800;
        break;
    case 5:
        D_0021DAE4 |= 8;
        break;
    case 7:
        D_0021DAE4 |= 0x200;
        break;
    }
    return r;
}

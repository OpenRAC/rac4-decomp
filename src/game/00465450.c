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



typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0x20 - 0x18];
} SaveMenuEntry;

typedef struct {
    u8 pad0[0x18];
    s16 f18;
    u8 pad1A[0x20 - 0x1A];
    SaveMenuEntry e[13];
    u8 pad1C0[0x1C4 - 0x1C0];
    s32 f1C4;
    u8 pad1C8[4];
    s32 f1CC;
} SaveSelectionState;


extern s32 D_0021EDD4;
extern s32 D_0021DADC;
extern s32 D_0021DAE4;



void func_00464AF8(s32 a0);

void func_00465450(void) {
    if (((SaveSelectionState *)&D_00171948)->f1C4 == 2 && ((SaveSelectionState *)&D_00171948)->f1CC < 0) {
        s32 flag = 0;
        if ((D_0021EDD4 == 0 && ((SaveSelectionState *)&D_00171948)->e[D_0021F16C].f14 == -1) || D_0021DADC != 0 ||
            (D_0021DAE4 & 0x4000)) {
            flag = 1;
        }
        if (flag) {
            D_0021DAE4 &= ~0x4000;
            if (D_0021F158 != 0) {
                ((void (*)(void))D_0021F158)();
                D_0021F158 = 0;
            }
            ((SaveSelectionState *)&D_00171948)->f18 = D_0021F16C;
            func_00464AF8(0x19);
        } else {
            func_00464AF8(0x1F);
        }
    }
}

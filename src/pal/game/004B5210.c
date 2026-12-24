/* cflags: @divpad -ffast-math */
/* PAL version of func_004B4348: the caption is scaled from its own size, after its text is set, instead of to
   a fixed size. */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Tri;

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA[2];
} Elem;

typedef struct {
    Elem items[0x40];
    s32 pad300;
} Table;

typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 fC;
    u8 pad10[4];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[4];
    s32 f2C;
    u8 f30[0x18];
    u8 f48[0x18];
    u8 pad60[0x24];
    s32 f84;
    u8 pad88[0xDC];
    s32 f164;
    u8 pad168[0x10];
    s32 f178;
} State;

typedef struct {
    u8 pad0[0xBD];
    u8 fBD;
} Struct;

extern State D_003097A8;
extern Tri D_003D1CE8[3];
extern void* D_00221848;
extern Struct D_00171DB8;
extern s32 D_0021F218;
extern Table D_001F8878[];
extern s32 D_003D1D40[];
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_0021DE98;
extern s32 D_003D1D10[11];
extern Pair D_003D1CB8[6];
extern u8 D_001CE140[];
extern u8 D_001CE148[];
extern u8 D_001CE150[];
void func_004FD1D0(s32*);
void* func_004A1A60(void*, s32);
s32 func_00504F68(void*, s32);
s32 func_00505040(void*, s32);
s32 func_005058E0(void*, f32, f32);
s32 func_005056E0(void*, f32*, f32*);
s32 func_00504238(void*, f32, f32);
s32 func_0054AB08(s32, s32);
void* func_0054A998(s32);
s32 func_0045E038(s32);
s32 func_00505238(void*, s32);
s32 func_004989C0(s32, s32);
s32 func_00505328(void*, s32);
void func_004B2BD8(void);
void func_004B2C28(void);
void func_004B2C50(void);
void func_004B41F8(s32, void*, s32, s32);
void func_00499CE0(s32);
s32 func_00499CA0(void*, s32);
s32 func_00506120(void*, s32);
s32 func_005054F8(void*, s32);
void func_00498C98(void*);
void func_004B4050(s32, void*);

void func_004B5210(void) {
    s32 i;
    s32 m;
    s32 s0;
    s32 s1;
    s32 s2;
    s32 j;
    s32 k;
    f32 width;
    f32 height;

    func_004FD1D0(&D_003097A8.f8);
    for (m = 0; m < 3; m++) {
        func_00504F68(func_004A1A60(&D_00221848, D_003D1CE8[m].f4), 0);
        func_00505040(func_004A1A60(&D_00221848, D_003D1CE8[m].f4), 1);
        func_00504F68(func_004A1A60(&D_00221848, D_003D1CE8[m].f0), 0);
        func_00505040(func_004A1A60(&D_00221848, D_003D1CE8[m].f0), 1);
        func_00504F68(func_004A1A60(&D_00221848, D_003D1CE8[m].f8), 0);
    }

    func_005058E0(func_004A1A60(&D_00221848, 0xE), 0.75f, 0.75f);
    func_00504238(func_004A1A60(&D_00221848, 0xE), 0.5f, 0.825f);

    if (D_003097A8.f8 != 0) {
        s0 = D_0021F218;
        s1 = D_0021DE98 % 20;
        if (*(s32*)((u8*)func_0054A998(func_0054AB08(s1, s0)) + 0x14) != 0) {
            func_00505238(func_004A1A60(&D_00221848, 0xE), func_0045E038(0x2F05));
            func_00505238(func_004A1A60(&D_00221848, 0x2C), func_0045E038(0x2F05));
        } else if (((Elem *)((u8 *)D_001F8878 + (((D_0021DE98 - 1) % 20) * 0x304 + s0 * 0xC)))->f9 == 1 &&
                   ((s1 == 1 && (s0 == 0xF || s0 == 0x17 || s0 == 0x26 || s0 == 0x27)) ||
                    (s1 != 1 && s0 == D_003D1D40[s1]))) {
            func_00505238(func_004A1A60(&D_00221848, 0xE), func_0045E038(0x3472));
            func_00505238(func_004A1A60(&D_00221848, 0x2C), func_0045E038(0x3472));
        } else {
            func_00505238(func_004A1A60(&D_00221848, 0xE), func_0045E038(0x3473));
            func_00505238(func_004A1A60(&D_00221848, 0x2C), func_0045E038(0x3473));
        }

        width = 0.0f;
        height = 0.0f;
        if (D_00171DB8.fBD == 3) {
            func_005056E0(func_004A1A60(&D_00221848, 0xE), &width, &height);
            func_005058E0(func_004A1A60(&D_00221848, 0xE), width * 0.625f, height * 0.625f);
        }

        if (D_0021EE54 == 0 && D_0021EE58 == 1 && D_003097A8.f18 > D_003097A8.f14) {
            s2 = func_004989C0(1, 0);
        } else {
            s2 = func_004989C0(0, 0);
        }
        for (j = 0; j < 11; j++) {
            func_00505328(func_004A1A60(&D_00221848, D_003D1D10[j]), s2);
        }
        for (i = 0; i < 6; i++) {
            func_00505328(func_004A1A60(&D_00221848, D_003D1CB8[i].f4), 0x80404040);
            func_00504F68(func_004A1A60(&D_00221848, D_003D1CB8[i].f4), 0);
            func_00504F68(func_004A1A60(&D_00221848, D_003D1CB8[i].f0), 0);
        }

        D_003097A8.f84 = 0;
        func_004B41F8(D_003097A8.fC, func_004B2BD8, 0x34, 0x255D);
        func_004B41F8(D_003097A8.f14, func_004B2C28, 0x32, (D_0021EE54 == 0 && D_0021EE58 == 1) ? 0x3474 : 0x1336);

        if (D_0021EE54 == 0 && D_0021EE58 == 1) {
            func_004B41F8(D_003097A8.f18, func_004B2C28, 0x32, 0x3475);
        }
        if (D_0021DE98 % 20 != 0xF) {
            func_004B41F8(D_003097A8.f24, func_004B2C50, 0x33, 0x101);
        }

        func_004B41F8(D_003097A8.f1C, func_004B2C28, 0x30, 0x3476);
        if (D_003097A8.f20 != 0) {
            func_004B41F8(D_003097A8.f20, func_004B2C28, 0x31, 0x31DD);
        }

        D_003097A8.f164 = D_003097A8.f2C;
        if (D_003097A8.f178 != 0) {
            func_00499CE0(D_003097A8.f178);
        }

        if (D_003097A8.f164 != 0) {
            func_00505238(func_004A1A60(&D_00221848, 0x2C), func_0045E038(0x2F06));
            D_003097A8.f178 = func_00499CA0(D_001CE140, -1);
        } else if (D_0021EE54 == 0 && D_0021EE58 == 1) {
            D_003097A8.f178 = func_00499CA0(D_001CE150, -1);
        } else {
            D_003097A8.f178 = func_00499CA0(D_001CE148, -1);
        }

        func_00506120(func_004A1A60(&D_00221848, 0x12), D_003097A8.f178);
        func_005054F8(func_004A1A60(&D_00221848, 0x12), 1);

        for (k = 0; k < D_003097A8.f164; k++) {
            func_00498C98(D_003097A8.f30 + k * 0x18);
        }

        switch (D_003097A8.f164) {
        case 1:
            func_004B4050(1, D_003097A8.f30);
            break;
        case 2:
            func_004B4050(0, D_003097A8.f30);
            func_004B4050(2, D_003097A8.f48);
            break;
        }
    } else {
        D_003097A8.f164 = 0;
        D_003097A8.f84 = 0;
        func_00505328(func_004A1A60(&D_00221848, 0xE), 0x803050FF);
        func_00505238(func_004A1A60(&D_00221848, 0xE), func_0045E038(0x2F09));
    }
}

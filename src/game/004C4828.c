/* cflags: */
/* C from the PAL source src/pal/game/004C5650.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct Menu {
    u8 pad0[0x1C];
    char x1C[0x10];
    char x2C[0x8];
    char x34[0x4];
    char x38[8][4];
    u8 pad58[0x1C];
} Menu;

typedef struct Profile {
    u8 pad0[0xBD];
    u8 xBD;
} Profile;

typedef struct Item {
    s32 id;
    u8 pad4[0x8];
} Item;

typedef struct Pair {
    s32 id;
    s32 x4;
} Pair;

typedef struct Count {
    s32 n;
} Count;

extern Menu D_0030B7F8[];
extern s32 D_00221880;
extern s32 D_00221888;
extern Profile D_00171D38;
extern Count *D_0021DDA4;
extern Item D_003D2180[];
extern Pair D_003D21F8[];
extern Pair D_003D2248[];
extern s32 D_003D2320[];
extern Pair D_003D22E0[];
extern Pair D_003D2298[];
extern s32 D_003D2168[];
extern s32 func_00505B20(void);
extern void func_00501638(s32 *, s32, s32);
extern void func_00505B70(s32, s32);
extern s32 func_004A1A60(s32 *, s32);
extern void func_00506B70(s32);
extern s32 func_00505DD0();
extern void func_00497AE0(s32, s32, s32, f32, f32);
extern void func_00506508(s32, s32, s32);
extern char *func_0045E038(s32);
extern s32 func_00505238(s32, char *);
extern s32 func_005058E0(s32, f32, f32);
extern void func_00430E80(s32);
extern s32 func_004989C0(s32, s32);
extern s32 func_00505328(s32, u32);
extern s32 func_005054F8(s32, s32);
extern s32 func_005061D8(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00505040(s32, s32);
extern s32 func_00506408(s32, s32, s32, f32);
extern s32 func_005066C0();
extern void func_005065F8(s32, s32, s32);
extern s32 func_004C2EE0(s32, s32);

// Sets up a menu page with two widget groups: widget scales chosen from
// byte 0xBD of D_00171D38, labels, one coloured widget per entry counted
// at D_0021DDA4, three widgets set with func_005061D8/func_00506408, and
// the widgets listed in the tables at D_003D2180..D_003D2320.
void func_004C4828(void)
{
    s32 ctx = func_00505B20();
    f32 one = 1.0f;
    Menu *m = &D_0030B7F8[ctx];
    Profile *prof;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 h;
    s32 g;
    f32 s;
    f32 rate;

    func_00501638(&D_00221880, 0x1F, -1);
    func_00505B70(0xF, D_00221880);
    func_00506B70(func_004A1A60(&D_00221880, -1));
    g = D_00221880;
    func_00505DD0(g, func_004A1A60(&D_00221880, -1));
    h = func_004A1A60(&D_00221880, 0x4C);
    func_00497AE0(h, func_004A1A60(&D_00221880, -1), 0, one, 0.0f);
    func_00506508(func_004A1A60(&D_00221880, -1), 1, 1);
    func_00501638(&D_00221888, 0x20, -1);
    func_00505DD0(func_004A1A60(&D_00221880, -1), D_00221888);
    func_00505238(func_004A1A60(&D_00221880, 0x3C), func_0045E038(0x3050));
    func_00505238(func_004A1A60(&D_00221880, 0x3D), func_0045E038(0x3051));
    func_00505238(func_004A1A60(&D_00221880, 0x3E), func_0045E038(0x3052));
    prof = &D_00171D38;
    if (prof->xBD == 2) {
        s = 0.87f;
        func_005058E0(func_004A1A60(&D_00221880, 0x4A), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x48), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x47), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x42), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x4B), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x49), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x46), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x3C), one, one);
        func_005058E0(func_004A1A60(&D_00221880, 0x3D), one, one);
        func_005058E0(func_004A1A60(&D_00221880, 0x3E), one, one);
        func_005058E0(func_004A1A60(&D_00221888, 0x4F), 0.98f, 0.98f);
    }
    if (prof->xBD == 3) {
        s = 0.95f;
        func_005058E0(func_004A1A60(&D_00221880, 0x4A), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x48), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x47), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x42), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x4B), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x49), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x46), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x3C), one, one);
        func_005058E0(func_004A1A60(&D_00221880, 0x3D), one, one);
        func_005058E0(func_004A1A60(&D_00221880, 0x3E), one, one);
    }
    if (prof->xBD == 4) {
        s = 0.95f;
        func_005058E0(func_004A1A60(&D_00221880, 0x4A), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x48), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x47), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x42), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x4B), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x49), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x46), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x3C), one, one);
        func_005058E0(func_004A1A60(&D_00221880, 0x3D), one, one);
        func_005058E0(func_004A1A60(&D_00221880, 0x3E), one, one);
        func_005058E0(func_004A1A60(&D_00221888, 0x4F), 0.88f, 0.88f);
    }
    if (prof->xBD == 5) {
        s = 0.9f;
        func_005058E0(func_004A1A60(&D_00221880, 0x4A), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x48), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x47), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x42), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x4B), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x49), s, s);
        func_005058E0(func_004A1A60(&D_00221880, 0x46), s, s);
        func_005058E0(func_004A1A60(&D_00221888, 0x4F), 0.85f, 0.85f);
    }
    for (i = 0; i < D_0021DDA4->n; i++) {
        func_00430E80(func_004A1A60(&D_00221880, i + 0xDC));
        func_005058E0(func_004A1A60(&D_00221880, i + 0xDC), 0.04f, 0.0533332f);
        func_00505328(func_004A1A60(&D_00221880, i + 0xDC), func_004989C0(i, 0));
        func_005054F8(func_004A1A60(&D_00221880, i + 0xDC), 0x7581);
        g = D_00221880;
        func_00505DD0(g, func_004A1A60(&D_00221880, i + 0xDC));
    }
    rate = 0.00031f;
    func_00505238(func_004A1A60(&D_00221888, 0x4F), func_0045E038(0x3053));
    func_00505238(func_004A1A60(&D_00221880, 0x48), func_0045E038(0x239F));
    func_00505238(func_004A1A60(&D_00221880, 0x4A), func_0045E038(0x239E));
    func_00505238(func_004A1A60(&D_00221880, 0x47), func_0045E038(0x3054));
    func_00505238(func_004A1A60(&D_00221880, 0x42), func_0045E038(0x3055));
    func_00505238(func_004A1A60(&D_00221880, 0x40), func_0045E038(0x239C));
    func_00505238(func_004A1A60(&D_00221880, 0x4B), m->x1C);
    func_00505238(func_004A1A60(&D_00221880, 0x49), m->x2C);
    func_00505238(func_004A1A60(&D_00221880, 0x46), m->x34);
    func_005061D8(func_004A1A60(&D_00221888, 0x53), 1, 1, 1, 0, 0, 0, 0, 0);
    func_00505040(func_004A1A60(&D_00221888, 0x53), 1);
    func_00506408(func_004A1A60(&D_00221888, 0x53), 0xB4, 10, rate);
    func_00505238(func_004A1A60(&D_00221888, 0x51), func_0045E038(0x304F));
    func_005061D8(func_004A1A60(&D_00221888, 0x51), 1, 1, 1, 0, 0, 0, 0, 0);
    func_00505040(func_004A1A60(&D_00221888, 0x51), 1);
    func_00506408(func_004A1A60(&D_00221888, 0x51), 0xB4, 10, rate);
    func_00505238(func_004A1A60(&D_00221888, 0x50), func_0045E038(0x304E));
    func_005061D8(func_004A1A60(&D_00221888, 0x50), 1, 1, 1, 0, 0, 1, 0, 0);
    func_005066C0(func_004A1A60(&D_00221888, 0x50), 0x400, 1);
    func_005065F8(func_004A1A60(&D_00221888, 0x50), 0, 1);
    func_00505040(func_004A1A60(&D_00221888, 0x50), 1);
    func_00506408(func_004A1A60(&D_00221888, 0x50), 0xB4, 20, 0.001f);
    for (i = 0; i < 10; i++) {
        func_00505040(func_004A1A60(&D_00221880, D_003D2180[i].id), 1);
        h = func_004A1A60(&D_00221880, D_003D2180[i].id);
        func_00505328(h, func_004C2EE0(i, 0));
    }
    for (j = 9; j >= 0; j--) {
        func_00505040(func_004A1A60(&D_00221880, D_003D21F8[9 - j].id), 1);
        func_00505040(func_004A1A60(&D_00221888, D_003D2248[9 - j].id), 1);
    }
    for (k = 0; k < 8; k++) {
        func_00505238(func_004A1A60(&D_00221888, D_003D2320[k]), m->x38[k]);
        func_00505040(func_004A1A60(&D_00221888, D_003D22E0[k].id), 1);
        func_00505040(func_004A1A60(&D_00221888, D_003D2298[k + 1].id), 1);
    }
    for (l = 5; l >= 0; l--) {
        func_00505040(func_004A1A60(&D_00221888, D_003D2168[5 - l]), 1);
    }
}

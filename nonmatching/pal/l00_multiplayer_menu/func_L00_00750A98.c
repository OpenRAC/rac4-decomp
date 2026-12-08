/* cflags: -fmove-all-movables */
/* Not matched: PAL SCES_532.85.
 * BYTES 26/812 (11 words differ).
 * Frame, loop and the n>0 branch match; in the n==0 branch retail loads p->xE0 into v0 and moves it to a0 after
 * the 8-byte struct copy, where ours loads it into a3 after the a1/a2 constants (scheduling and allocation only).
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00750A98 nonmatching/pal/l00_multiplayer_menu/func_L00_00750A98.c --diff
 */
#include "common.h"

typedef struct Pair {
    s32 a;
    s32 b;
} Pair;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x24];
    void (*x24)(VObj *, s32, s32);
    u8 pad28[0x80 - 0x28];
    void (*x80)(VObj *, s32, void *);
    u8 pad84[0xA4 - 0x84];
    void (*xA4)(VObj *, s32);
    s32 (*xA8)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct Info {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
    s32 x38;
    s32 x3C;
    s32 x40;
    s32 x44;
    s32 x48;
    s32 x4C;
    s32 x50;
    s32 x54;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
    s32 x68;
    s32 x6C;
    s32 x70;
    s32 x74;
    s32 x78;
    s32 x7C;
    s32 x80;
    s32 x84;
    s32 x88;
} Info;

typedef struct Item {
    u8 pad0[0x1C];
    s32 x1C;
    char x20[0x20];
    Info x40;
} Item;

typedef struct Group {
    s32 x0;
    s32 x4;
    Item **x8;
} Group;

typedef struct List {
    u8 x0;
    s32 x4;
    u8 pad8[0x10 - 0x8];
    s32 x10;
    u8 pad14[0x28 - 0x14];
    Group x28[1];
} List;

typedef struct Ctx {
    u8 pad0[0x38];
    List *x38;
} Ctx;

typedef struct Style {
    u8 pad0[0x1C];
    f32 x1C;
} Style;

typedef struct Obj {
    u8 pad0[0xE0];
    VObj *xE0;
    u8 padE4[0x240 - 0xE4];
    s32 x240;
    u8 pad244[0x6E0 - 0x244];
    s32 x6E0;
    s32 x6E4;
    s32 x6E8[64];
    Info x7E8[64];
} Obj;

f32 D_L00_002213E0 = 0.28f;
extern char D_L00_002213C8[];
extern Ctx *D_002234A4;

extern s32 func_L00_0069D9B8(u32);
extern void func_L00_00769F98(char *, const char *, s32, f32, f32, f32);
extern s32 func_0045E850(s32);

void func_L00_00750A98(Obj *p)
{
    char buf[64][16];
    char *labels[64];
    Pair arg;
    Pair text;
    List *list = D_002234A4->x38;
    Group *group = NULL;
    s32 sel;
    s32 n;
    s32 i;
    s32 r;
    s32 id;

    if (list->x0 && list->x4 >= 0) {
        group = &list->x28[list->x4];
    }
    if (group == NULL || list->x10 == p->x6E0) {
        return;
    }
    p->x6E0 = list->x10;
    p->x6E4 = group->x4;
    if (p->x6E4 > 64) {
        p->x6E4 = 64;
    }
    id = -1;
    r = p->xE0->x58->xA8(p->xE0);
    if (r != -1) {
        id = p->x6E8[r];
    }
    n = 0;
    sel = 0;
    for (i = 0; i < p->x6E4; i++) {
        Item *it = group->x8[i];

        if (it->x40.x0 != 0) {
            f32 scale = 1.0f;
            Style *style = (Style *)func_L00_0069D9B8(p->x240 | 0x30);

            if (style) {
                scale = style->x1C;
            }
            func_L00_00769F98(buf[n], it->x20, 0, scale, D_L00_002213E0, 1.0f);
            labels[n] = buf[n];
            p->x6E8[n] = it->x1C;
            p->x7E8[n] = it->x40;
            if (id == it->x1C) {
                sel = n;
            }
            n++;
        }
    }
    p->x6E4 = n;
    if (n > 0) {
        p->xE0->x58->x80(p->xE0, n, labels);
        p->xE0->x58->xA4(p->xE0, sel);
        p->xE0->x58->x24(p->xE0, 2, 0);
    } else {
        text.a = (s32)D_L00_002213C8;
        text.b = func_0045E850(0x101A);
        arg = text;
        p->xE0->x58->x24(p->xE0, 3, 0);
        p->xE0->x58->x80(p->xE0, 2, &arg);
    }
}

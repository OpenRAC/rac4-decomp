/* Not matched: PAL SCES_532.85.
 * BYTES 18/820 (7 words differ).
 * Only the D_002234A4->x44 read before func_L00_00770AD8 differs: retail sets o = 0 in
 * the beqz delay slot with the global in $a0; this version hoists move $s0,0 into the delay
 * slot of the func_L00_00710CD8 call and branches with bnezl. Retail also passes p+0xCC8 to
 * func_L00_00710CD8, which src/ declares as taking no argument.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007343B8 nonmatching/pal/l00_multiplayer_menu/func_L00_007343B8.c --diff
 */
#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x54 - 0x24];
    void (*x54)(VObj *, s32);
    u8 pad58[0xE8 - 0x58];
    void (*xE8)(VObj *, void *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0;
    VObj *xB4;
    VObj *xB8;
    VObj *xBC;
    VObj *xC0;
    VObj *xC4;
    VObj *xC8;
    VObj *xCC;
    VObj *xD0;
    VObj *xD4;
    VObj *xD8;
    VObj *xDC;
    VObj *xE0;
    VObj *xE4;
    VObj *xE8;
    VObj *xEC;
    VObj *xF0;
    VObj *xF4;
    VObj *xF8;
    VObj *xFC;
    VObj *x100;
    VObj *x104;
    u8 pad108[0x274 - 0x108];
    u8 x274;
    u8 pad275[0xCBC - 0x275];
    s32 xCBC;
    s32 xCC0;
    s32 xCC4;
    u8 xCC8[0x112C - 0xCC8];
    u8 x112C;
} Obj;

typedef struct {
    u8 pad0[0x44];
    void *x44;
} Glob;

extern Glob *D_002234A4;
extern u8 D_00221038__pal[];
extern u8 D_00221070__pal[];

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071F230(Obj *);
extern s32 func_0045E850(s32);
extern void func_L00_0070CD80(s32, s32);
extern void func_L00_00710CD8(void *);
extern void func_L00_00770AD8(void *, s32);
extern s32 func_L00_00770BE8(u8 *);
extern s32 func_L00_00770C70(s32, s32);

void func_L00_007343B8(Obj *p) {
    s32 i;
    void *o;
    Glob *g;

    func_L00_0071FC90(p, 0x21, 0xFFFFFFFF);
    func_L00_0071F230(p);
    p->xFC->x58->xE8(p->xFC, D_00221038__pal);
    p->x104->x58->xE8(p->x104, (void *)func_0045E850(0xCD5));
    p->xB0->x58->x20(p->xB0, 1, 0);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB8->x58->x20(p->xB8, 1, 0);
    p->xBC->x58->x20(p->xBC, 1, 0);
    p->xC0->x58->x20(p->xC0, 1, 0);
    p->xC4->x58->x20(p->xC4, 1, 0);
    p->xC8->x58->x20(p->xC8, 1, 0);
    p->xCC->x58->x20(p->xCC, 1, 0);
    p->xD0->x58->x20(p->xD0, 1, 0);
    p->xD4->x58->x20(p->xD4, 1, 0);
    p->xD8->x58->x20(p->xD8, 1, 0);
    p->xDC->x58->x20(p->xDC, 1, 0);
    p->xE0->x58->x20(p->xE0, 1, 0);
    p->xE4->x58->x20(p->xE4, 1, 0);
    p->xE8->x58->x20(p->xE8, 1, 0);
    p->xEC->x58->x20(p->xEC, 1, 0);
    p->xF0->x58->x20(p->xF0, 1, 0);
    p->xF4->x58->x20(p->xF4, 1, 0);
    p->xF8->x58->x20(p->xF8, 1, 0);
    p->xFC->x58->x20(p->xFC, 2, 0);
    p->x100->x58->x54(p->x100, 0);
    p->x100->x58->xE8(p->x100, D_00221070__pal);
    p->x100->x58->x20(p->x100, 2, 0);
    p->x104->x58->x20(p->x104, 2, 0);
    for (i = 0; i < 0x46; i++) {
        func_L00_0070CD80((s32)p->xCC8, i);
    }
    func_L00_00710CD8(p->xCC8);
    g = D_002234A4;
    if (g != NULL) {
        o = g->x44;
    } else {
        o = NULL;
    }
    func_L00_00770AD8(o, (s32)func_L00_00770C70);
    func_L00_00770BE8(o);
    p->x274 = 0;
    p->x112C = 0;
    p->xCBC = 0;
    p->xCC0 = 0;
    p->xCC4 = 0;
}

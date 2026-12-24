#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x78 - 0x24];
    s32 (*x78)(VObj *);
    u8 pad7C[0xA8 - 0x7C];
    s32 (*xA8)(VObj *);
    u8 padAC[0xE8 - 0xAC];
    void (*xE8)(VObj *, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0;
    u8 padB4[0xC8 - 0xB4];
    VObj *xC8;
    VObj *xCC;
    u8 padD0[0xD8 - 0xD0];
    VObj *xD8;
    u8 padDC[0xE8 - 0xDC];
    VObj *xE8;
    u8 padEC[0xF0 - 0xEC];
    VObj *xF0;
    u8 padF4[0x260 - 0xF4];
    s32 x260;
} Obj;

typedef struct {
    u8 pad0[0x162];
    s16 x162;
    u8 pad164[0x1E0 - 0x164];
} Entry;

s32 D_002213B8 = 0;
s32 D_002213C8 = -1;
extern s32 D_00171D44[];
extern s32 D_00171950[];
extern Entry D_003DB030[];
extern Entry D_001DFD70[];
extern char D_002215A0[];

extern s32 func_0011A2DC(void *, void *, s32);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_0045E038(s32);
extern void func_L00_00717DF0(s32, s32);
extern void func_L00_007533F0(Obj *, s32);

#define PR(k) { char *f = D_002215A0; func_0011D920(buf, f, func_0045E038(k)); p->x260 = 1; }

/* Fills in a menu page again: passes a changed choice on, and shows whether the edited entry differs from the saved one. */
void func_L00_00753228(Obj *p) {
    char buf[32];
    s32 old;
    s32 r;
    s32 s;
    Entry *e;

    old = D_002213C8;
    r = p->xD8->x58->xA8(p->xD8);
    D_002213C8 = r;
    if (old != r) {
        func_L00_00717DF0(r, 0);
    }
    func_L00_007533F0(p, 1);
    e = &D_003DB030[D_002213B8];
    D_00171D44[0] = e->x162;
    if (func_0011A2DC(e, &D_001DFD70[D_002213B8], 0x1E0) != 0) {
        PR(0x1256);
    } else {
        PR(0x100);
    }
    s = func_0045E038(0x1CAB);
    if (D_00171950[0] != 2) {
        p->xE8->x58->xE8(p->xE8, s);
        p->xE8->x58->x20(p->xE8, 3, 0);
    } else {
        p->xE8->x58->xE8(p->xE8, s);
        p->xE8->x58->x20(p->xE8, 2, 0);
    }
    p->xF0->x58->xE8(p->xF0, func_0045E038(0x100));
    p->xB0->x58->x20(p->xB0, 4, 0);
    if (p->xC8->x58->x78(p->xC8) != 0) {
        p->xCC->x58->x20(p->xCC, 4, 0);
    } else {
        p->xCC->x58->x20(p->xCC, 3, 0);
    }
}

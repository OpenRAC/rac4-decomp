#include "common.h"
#include "names/pal/core.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x28 - 0x24];
    void (*x28)(VObj *, char *);
    u8 pad2C[0x48 - 0x2C];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
    u8 pad58[0xE4 - 0x58];
    void (*xE4)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB4];
    VObj *xB4;
    VObj *xB8;
    VObj *xBC;
    VObj *xC0[13];
    VObj *xF4;
    VObj *xF8;
    VObj *xFC;
    VObj *x100;
    VObj *x104;
    VObj *x108;
    VObj *x10C;
    VObj *x110;
    VObj *x114;
    u8 pad118[0x26D - 0x118];
    u8 x26D;
    u8 x26E;
    u8 pad26F[0x27E - 0x26F];
    u8 x27E;
    u8 pad27F[0x280 - 0x27F];
    s32 x280;
    u8 pad284[0x288 - 0x284];
    s32 x288;
    u8 x28C;
    u8 x28D;
    u8 x28E;
    u8 x28F;
} Obj;

typedef struct {
    u8 pad0[0xBD];
    u8 xBD;
} State;

typedef struct {
    u8 pad0[0x3C];
    s32 x3C;
} Glob;

extern State D_00171DB8;
extern u8 D_00220AD0;
extern u8 D_00220AD1;
extern char D_00221438[];
extern char D_00221440[];
extern Glob *D_002234A4;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern void func_L00_0071F230(Obj *);
extern s32 func_0045E850(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void func_L00_0070DEB0(VObj *);
extern void func_L00_0070DF20(VObj *);
extern int func_L00_0076CA60(void *, int);

void func_L00_00754C90(Obj *p) {
    char buf[80];
    s32 i;

    func_L00_0071FC90(p, 0x18, 0xFFFFFFFF);
    for (i = 0; i < 13; i++) {
        VObj *o = p->xC0[i];
        o->x58->x54(o, 0);
        o->x58->x20(o, 2, 0);
        o->x58->xE4(o);
    }
    p->xF4->x58->x20(p->xF4, 3, 0);
    p->xF8->x58->x20(p->xF8, 3, 0);
    p->xFC->x58->x20(p->xFC, 3, 0);
    p->x100->x58->x20(p->x100, 0, 0);
    p->x104->x58->x20(p->x104, 3, 0);
    p->x108->x58->x20(p->x108, 0, 0);
    p->x10C->x58->x20(p->x10C, 0, 0);
    p->x110->x58->x20(p->x110, 0, 0);
    p->x114->x58->x20(p->x114, 0, 0);
    p->xBC->x58->x20(p->xBC, 1, 0);
    func_L00_0071FD20(p, 0x43, 1, 0x15, 0x14);
    func_L00_0071FD20(p, 0x44, 2, 3, 0xFFFFFFFF);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB8->x58->x20(p->xB8, 1, 0);
    libc_sprintf(buf, D_00221438, func_0045E850(0x1334), func_0045E850(0x1335));
    p->xC0[7]->x58->x28(p->xC0[7], buf);
    libc_sprintf(buf, D_00221438, func_0045E850(0x1336), func_0045E850(0x1337));
    p->xC0[8]->x58->x28(p->xC0[8], buf);
    libc_sprintf(buf, D_00221438, func_0045E850(0x3646), D_00221440);
    p->xC0[9]->x58->x28(p->xC0[9], buf);
    if (D_00171DB8.xBD == 3) {
        f32 s = 0.9f;
        p->xC0[7]->x58->x48(p->xC0[7], s, s);
        s = 0.8f;
        p->xC0[9]->x58->x48(p->xC0[9], s, s);
    }
    func_L00_0071F230(p);
    p->x28E = 0;
    {
        s32 one = 1;
        p->x27E = one;
    }
    p->x28F = 0;
    p->x28D = 0;
    func_L00_0076CA60((void *)D_002234A4->x3C, 0);
    p->x280 = -1;
    p->x288 = -1;
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DEB0(p->xB8);
    func_L00_0070DF20(p->xB4);
    p->x28C = 1;
    p->x26E = 1;
    p->x26D = 1;
}

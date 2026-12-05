#include "common.h"

typedef struct Widget Widget;
typedef struct WidgetVt {
    u8 pad0[0x48];
    void (*setScale)(Widget *, f32, f32);
    u8 pad4C[0xE8 - 0x4C];
    void (*setText)(Widget *, char *);
} WidgetVt;
struct Widget {
    u8 pad0[0x58];
    WidgetVt *vt;
};

typedef struct Obj {
    u8 pad0[0xC8];
    Widget *xC8;
    u8 padCC[0xF4 - 0xCC];
    Widget *xF4[5];
    u8 pad108[0x240 - 0x108];
    s32 x240;
    u8 pad244[0x350 - 0x244];
    s32 x350;
    u8 pad354[0x370 - 0x354];
    u8 x370[0x50];
    u8 x3C0;
} Obj;

typedef struct Pair {
    s32 a;
    char *b;
} Pair;

typedef struct Pairs {
    Pair p[3];
} Pairs;

typedef struct Prof {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0xB8 - 0x38];
    u8 xB8;
    u8 padB9[0xFD - 0xB9];
    u8 xFD;
    char xFE[0x258 - 0xFE];
    s32 x258;
} Prof;

typedef struct Room {
    s32 x0;
    u8 pad4[0x7B9 - 0x4];
    u8 x7B9;
} Room;

typedef struct Glob {
    u8 pad0[0x3C];
    s32 x3C;
    s32 x40;
    u8 pad44[0x68 - 0x44];
    s32 x68;
} Glob;

s32 D_002211C8 = 0;
s32 D_002211CC = 0;
u8 D_002211D0 = 0;
u8 D_002211D1 = 0;
extern u8 D_00220AD0;
extern u8 D_00220AD1;
extern u8 D_00171DB8[];
extern Prof D_001721E0;
extern Room D_001E0DF8;
extern Glob *D_002234A4;
extern char D_004BD200[];

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071F230(Obj *);
extern void *func_0011A518(void *, s32, s32);
extern char *func_0045E850(s32);
extern s32 func_L00_006A0AF8(s32, char *);
extern void func_L00_00741338(Obj *);
extern void func_L00_00741530(Obj *);
extern void func_L00_007420E8(Obj *);
extern void func_00162768(s32);
extern void func_L00_0076E900(s32);
extern s32 func_L00_007803D0(void);
extern char *func_0011A9EC(void *, void *);
extern s32 func_L00_00781FD8(s32);
extern s32 func_0011D878(char *, s32, char *, ...);
extern void func_L00_00771D28(s32, char *, Room *, s32, void *, s32);
extern void func_L00_0073F158(void);

void func_L00_0073FCF0(Obj *self) {
    Pairs arr;
    Pairs t;
    char buf[0x100];
    char name[0x40];
    u32 i;
    s32 j;

    func_L00_0071FC90(self, 0x1A, 0xFFFFFFFF);
    func_L00_0071F230(self);
    func_0011A518(&t.p[0], 0, 8);
    t.p[0].a = 0x2C;
    t.p[0].b = func_0045E850(0x240D);
    func_0011A518(&t.p[1], 0, 8);
    t.p[1].a = 0x2B;
    t.p[1].b = func_0045E850(0x23C6);
    func_0011A518(&t.p[2], 0, 8);
    t.p[2].a = 0x2A;
    t.p[2].b = func_0045E850(0x100);
    arr = t;
    for (i = 0; i < 3; i++) {
        func_L00_006A0AF8(self->x240 | arr.p[i].a, arr.p[i].b);
    }
    func_L00_00741338(self);
    func_L00_00741530(self);
    func_L00_007420E8(self);
    self->xC8->vt->setText(self->xC8, func_0045E850(0x1297));
    if (D_00171DB8[0xBD] == 2) {
        for (j = 0; j < 5; j++) {
            self->xF4[j]->vt->setScale(self->xF4[j], 0.9f, 0.9f);
        }
    }
    if (D_001721E0.x258 == 0) {
        func_00162768(1);
    }
    self->x350 = 0;
    D_002211C8 = -1;
    D_00220AD0 = 1;
    D_002211CC = -1;
    D_002211D0 = 0;
    D_002211D1 = 0;
    D_00220AD1 = 0;
    if (D_001721E0.xB8 != 0 && D_001721E0.xFD != 0) {
        func_L00_0076E900(D_002234A4->x3C);
    }
    self->x3C0 = 0;
    if (D_001E0DF8.x0 > 0) {
        D_001E0DF8.x7B9 = func_L00_007803D0() == 2;
        if (D_002234A4 != 0) {
            s32 room = D_002234A4->x40;
            if (room != 0) {
                s32 who = D_002234A4->x68;
                func_0011A9EC(name, D_001721E0.xFE);
                func_0011D878(buf, 0x100, D_004BD200, D_001721E0.x34, func_L00_00781FD8(who));
                func_L00_00771D28(room, buf, &D_001E0DF8, 0x888, (void *)func_L00_0073F158, 0);
            }
        }
    }
    func_0011A518(self->x370, 0, 0x50);
}

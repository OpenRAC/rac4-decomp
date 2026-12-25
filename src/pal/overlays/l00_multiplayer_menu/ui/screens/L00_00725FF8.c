#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x54 - 0x24];
    void (*x54)(VObj *, s32);
    u8 pad58[0xE8 - 0x58];
    void (*xE8)(VObj *, s32);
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
    u8 padBC[0xC0 - 0xBC];
    VObj *xC0;
    VObj *xC4;
    u8 padC8[0x240 - 0xC8];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
    u8 x264;
    u8 pad265[0x268 - 0x265];
    s32 x268;
    u8 pad26C[0x274 - 0x26C];
    u8 x274;
} Obj;

typedef struct {
    u8 pad0[0x3C];
    s32 x3C;
} Glob;

extern u8 D_00171E75[];
extern u8 D_00220AD0;
extern u8 D_00220AD1;
extern Glob *D_002234A4;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071FFC0(s32, f32, f32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern s32 func_00506000(s32, s32);
extern void func_L00_0071F230(Obj *);
extern s32 func_0045E850(s32);
extern void func_L00_0070DEB0(VObj *);
extern void func_L00_0070DF20(VObj *);
extern int func_L00_0076CA60(void *, int);

void func_L00_00725FF8(Obj *p) {
    func_L00_0071FC90(p, 0x14, 0xFFFFFFFF);
    if (D_00171E75[0] == 4) {
        func_L00_0071FFC0(p->x240 | 0x16, -0.01f, 0.0f);
    }
    func_L00_0071FD20(p, 0, 1, 9, 0xA);
    func_L00_0071FD20(p, 1, 2, 3, 0xFFFFFFFF);
    func_00506000(p->x240 | 0x10, 0);
    func_00506000(p->x240 | 0x11, 0);
    func_00506000(p->x240 | 0xF, 0);
    func_L00_0071F230(p);
    p->xB8->x58->xE8(p->xB8, func_0045E850(0x1010));
    p->xB8->x58->x20(p->xB8, 3, 0);
    p->xB8->x58->x54(p->xB8, 0);
    p->xC4->x58->xE8(p->xC4, 0);
    p->xC0->x58->x20(p->xC0, 1, 0);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB0->x58->x20(p->xB0, 1, 0);
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DEB0(p->xB0);
    func_L00_0070DF20(p->xB4);
    p->x268 = 0;
    p->x260 = 0;
    func_L00_0076CA60((void *)D_002234A4->x3C, 0);
    p->x264 = 1;
    p->x274 = 0;
}

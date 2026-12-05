#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x58 - 0x24];
    s32 (*x58)(VObj *, s32, f32, f32);
    u8 pad5C[0xA8 - 0x5C];
    s32 (*xA8)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0;
    u8 padB4[0xD8 - 0xB4];
    VObj *xD8;
    u8 padDC[0xE4 - 0xDC];
    VObj *xE4;
    u8 padE8[0x240 - 0xE8];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
    u8 pad264[0x26C - 0x264];
    s32 x26C[5];
} Obj;

s32 D_L00_00221484 = 0;
s32 D_00221488 = 0;
s32 D_0022148C = 0;
extern s32 D_00171DB8[];
extern u8 D_0021F50D;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_006A14B8(s32);
extern s32 func_L00_006A1230(s32, f32, f32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern void func_L00_0071F230(Obj *);
extern void func_L00_00757F78(Obj *);
extern void func_L00_00757F50(s32);
extern void func_L00_0071B998(s32, s32, s32, s32, s32, s32, f32, f32, f32);

void func_L00_007572A0(Obj *p) {
    s32 i;
    s32 r;
    s32 t;

    func_L00_0071FC90(p, 0x17, 0xFFFFFFFF);
    func_L00_006A14B8(2);
    func_L00_006A1230(p->x240 | 0x20, 0.9f, 0.9f);
    func_L00_0071FD20(p, 0x43, 1, 0x15, 0x16);
    func_L00_0071FD20(p, 0x44, 2, 3, 0xFFFFFFFF);
    func_L00_0071F230(p);
    p->xE4->x58->x20(p->xE4, 2, 0);
    func_L00_00757F78(p);
    p->x260 = 1;
    func_L00_00757F50(0xA);
    D_0022148C = 0;
    for (i = 4; i >= 0; i--) {
        p->x26C[i] = -1;
    }
    p->xB0->x58->x58(p->xB0, 1, 0.4f, 0.0f);
    D_L00_00221484 = D_00171DB8[3];
    D_0021F50D = 1;
    r = (*(VObj **)((u8 *)p + 0xD8))->x58->xA8(*(VObj **)((u8 *)p + 0xD8));
    D_00221488 = r;
    func_L00_0071B998(r, 1, 0x118, 0x1E0, 0x50, 0x17C, 0.04f, -0.66f, -2.26f);
}

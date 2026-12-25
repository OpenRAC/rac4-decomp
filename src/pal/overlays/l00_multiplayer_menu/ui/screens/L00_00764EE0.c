#include "common.h"
#include "names/pal/core.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xA4];
    s32 xA4;
    u8 padA8[0xB0 - 0xA8];
    VObj *xB0;
    VObj *xB4;
    VObj *xB8;
    VObj *xBC;
    VObj *xC0;
    VObj *xC4;
    VObj *xC8;
    VObj *xCC;
    VObj *xD0;
    u8 padD4[0x230 - 0xD4];
    s32 x230;
    u8 pad234[0x240 - 0x234];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
    s32 x264;
    s32 x268;
    s32 x26C;
    s32 x270;
    s32 x274;
    s32 x278;
    u8 x27C;
    u8 x27D;
    u8 x27E;
    u8 x27F;
    u8 pad280[0xBB4A - 0x280];
    u8 xBB4A;
    u8 padBB4B[0xBB54 - 0xBB4B];
    u8 xBB54[0xF0];
    u8 xBC44[0x5A];
} Obj;

extern u8 D_00220AD0;
extern u8 D_00220AD1;

extern void func_L00_0071BE28();
extern s32 func_00506000(s32, s32);
extern void func_L00_0071F230(Obj *);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern s32 func_L00_0077A740(void);
extern u32 func_L00_0077A748(void);
extern u32 func_L00_0077A758(void);
extern void *libc_memset(void *, s32, s32);
extern void *func_L00_0070DEB0(void *);
extern void *func_L00_0070A138(void *);

void func_L00_00764EE0(Obj *p) {
    func_L00_0071BE28(p, 0x31, 0xFFFFFFFF);
    func_00506000(p->x240 | 7, 0);
    func_00506000(p->x240 | 8, 0);
    func_00506000(p->x240 | 6, 0);
    func_00506000(p->x240 | 0x1A, 0);
    func_00506000(p->x240 | 0x1B, 0);
    func_00506000(p->x240 | 0x19, 0);
    func_L00_0071F230(p);
    func_L00_0071FD20(p, 0x47, 1, 0x2E, 0x2D);
    p->xB8->x58->x20(p->xB8, 1, 0);
    p->xC0->x58->x20(p->xC0, 1, 0);
    p->xC8->x58->x20(p->xC8, 1, 0);
    p->xD0->x58->x20(p->xD0, 1, 0);
    p->x268 = func_L00_0077A740();
    p->x26C = func_L00_0077A748();
    p->x270 = func_L00_0077A758();
    if (p->xA4 != 0x1D) {
        p->x230 = 0xC;
        p->xBB4A = 0;
        p->x274 = 0;
        p->x260 = 0;
        p->x264 = 0;
        p->x27C = 0;
        p->x27D = 0;
        p->x27E = 0;
        p->x27F = 0;
        p->x278 = -1;
        libc_memset(p->xBB54, 0, 0xF0);
        libc_memset(p->xBC44, 0, 0x5A);
    }
    p->xB0->x58->x20(p->xB0, 1, 0);
    p->xB4->x58->x20(p->xB4, 1, 0);
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DEB0(p->xB4);
    func_L00_0070A138(p->xB0);
}

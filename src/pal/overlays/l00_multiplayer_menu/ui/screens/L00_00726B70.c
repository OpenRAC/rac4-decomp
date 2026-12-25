#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
    u8 pad58[0x80 - 0x58];
    void (*x80)(VObj *, s32, s32 *);
    u8 pad84[0xA0 - 0x84];
    void (*xA0)(VObj *, s32);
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
    u8 padCC[0x240 - 0xCC];
    s32 x240;
    u8 pad244[0x264 - 0x244];
    u8 x264;
} Obj;

typedef struct {
    u8 pad0[0x3C];
    s32 x3C;
} Glob;

typedef struct {
    u8 pad0[0xBD];
    u8 xBD;
} State;

extern State D_00171DB8;
extern u8 D_00220AD1;
extern u8 D_00220AD0;
extern Glob *D_002234A4;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071FFC0(s32, f32, f32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern void func_L00_0071F230(Obj *);
extern s32 func_0045E850(s32);
extern void func_L00_0070DEB0(VObj *);
extern void func_L00_0070DF20(VObj *);
extern int func_L00_0076CA60(void *, int);

static inline void setv(Obj *p, s32 v) { p->x264 = v; }

void func_L00_00726B70(Obj *p) {
    s32 text[1];

    func_L00_0071FC90(p, 0x1C, 0xFFFFFFFF);
    if (D_00171DB8.xBD == 4) {
        func_L00_0071FFC0(p->x240 | 0x1E, -0.01f, 0.0f);
    }
    p->xB8->x58->x20(p->xB8, 2, 0);
    text[0] = func_0045E850(0x100F);
    p->xBC->x58->x80(p->xBC, 1, text);
    p->xBC->x58->x20(p->xBC, 3, 0);
    p->xBC->x58->x54(p->xBC, 0);
    p->xBC->x58->xA0(p->xBC, 1);
    func_L00_0071FD20(p, 6, 1, 0x19, 0x18);
    func_L00_0071FD20(p, 7, 2, 3, 0xFFFFFFFF);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB0->x58->x20(p->xB0, 1, 0);
    p->xC4->x58->x20(p->xC4, 1, 0);
    func_L00_0071F230(p);
    if (D_00171DB8.xBD == 3) {
        f32 s = 0.8f;
        p->xC4->x58->x48(p->xC4, s, s);
        p->xC8->x58->x48(p->xC8, s, s);
    }
    func_L00_0076CA60((void *)D_002234A4->x3C, 0);
    setv(p, 1);
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DF20(p->xB4);
    func_L00_0070DEB0(p->xB0);
}

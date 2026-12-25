#include "common.h"
#include "names/pal/level_00.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x1C];
    void (*x1C)(VObj *);
    void (*x20)(VObj *, s32, s32);
    void (*x24)(VObj *, s32, s32);
    u8 pad28[0x48 - 0x28];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0xF4 - 0x4C];
    s32 (*xF4)(VObj *);
    u8 padF8[0x13C - 0xF8];
    void (*x13C)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
    u8 pad5C[0xA8 - 0x5C];
    u8 xA8;
    u8 xA9;
    u8 padAA[0x250 - 0xAA];
    s32 x250;
    s32 x254;
    u8 pad258[0x264 - 0x258];
    u8 x264;
    u8 pad265[0x350 - 0x265];
    s32 x350;
};

typedef struct {
    u8 pad0[0xA8];
    u8 xA8;
    u8 xA9;
    u8 padAA[0xB0 - 0xAA];
    VObj *xB0;
    VObj *xB4;
    u8 padB8[0xC8 - 0xB8];
    VObj *xC8;
    VObj *xCC;
    VObj *xD0;
    VObj *xD4;
    VObj *xD8;
    u8 padDC[0xE4 - 0xDC];
    VObj *xE4;
    u8 padE8[0x240 - 0xE8];
    s32 x240;
    u8 pad244[0x2870 - 0x244];
    VObj *x2870;
    u8 x2874;
    u8 x2875;
    u8 pad2876[2];
    s32 x2878;
    s32 x287C;
    u8 x2880;
    u8 x2881;
    u8 x2882;
} Obj;

typedef struct {
    u8 pad0[0xB4];
    VObj *xB4;
} Ctx;

extern u8 D_00171DB8[];
extern u8 D_00220AD0;
extern u8 D_00220AD1;
extern Ctx *mp_menu_manager;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071FFC0(s32, f32, f32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern s32 func_00506000(s32, s32);
extern void func_L00_0071F230(Obj *);
extern void func_L00_007697C0(s32 id);
extern void func_L00_0070DEB0(VObj *);
extern s32 func_L00_0070DF20(VObj *);
extern void func_L00_0069FB20(s32, f32 *, f32 *);
extern void func_L00_00745850(VObj *, f32, f32);
extern void func_L00_00745F08(VObj *, s32);
extern void func_L00_007461E0(VObj *);
extern void func_L00_0070EF18(void);
extern void func_L00_0072D0E8(Obj *);

void func_L00_0072BF68(Obj *p) {
    f32 x;
    f32 y;
    VObj *q;

    func_L00_0071FC90(p, 0x2A, 0xFFFFFFFF);
    if (D_00171DB8[0xBD] == 4) {
        func_L00_0071FFC0(p->x240 | 0x2C, -0.01f, 0.0f);
    }
    func_L00_0071FD20(p, 0x46, 1, 0x26, 0x25);
    func_00506000(p->x240 | 0x2E, 0);
    func_00506000(p->x240 | 0x2D, 0);
    func_00506000(p->x240 | 0x1E, 0);
    func_00506000(p->x240 | 0x1F, 0);
    func_00506000(p->x240 | 0x1D, 0);
    func_00506000(p->x240 | 0xB, 0);
    func_00506000(p->x240 | 0xC, 0);
    func_00506000(p->x240 | 0xA, 0);
    func_L00_0071F230(p);
    func_L00_007697C0(0xAC);
    p->xB0->x58->x20(p->xB0, 1, 0);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xC8->x58->x20(p->xC8, 2, 0);
    p->xCC->x58->x20(p->xCC, 2, 0);
    p->xD0->x58->x24(p->xD0, 4, 0);
    p->xD4->x58->x24(p->xD4, 4, 0);
    p->xD8->x58->x20(p->xD8, 2, 0);
    if (D_00171DB8[0xBD] == 5) {
        p->xE4->x58->x48(p->xE4, 0.9f, 0.9f);
    } else if (D_00171DB8[0xBD] == 3) {
        p->xE4->x58->x48(p->xE4, 0.9f, 0.9f);
    }
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DEB0(p->xB4);
    func_L00_0070DF20(NULL);
    q = mp_menu_manager->xB4;
    p->x2870 = q;
    p->x2874 = q->xA8;
    p->x2875 = q->xA9;
    p->x2878 = q->x250;
    p->x287C = q->x254;
    q->xA8 = p->xA8;
    {
        u8 b = p->xA9;
        p->x2870->xA9 = b;
    }
    p->x2870->x264 = 0;
    p->x2870->x58->x13C(p->x2870);
    func_L00_0069FB20(p->x240 | 2, &x, &y);
    func_L00_00745850(p->x2870, x, y);
    func_L00_00745F08(p->x2870, p->xD4->x58->xF4(p->xD4));
    p->x2870->x350 = 0x3F;
    func_L00_007461E0(p->x2870);
    p->x2880 = 0;
    p->x2881 = 0;
    p->x2870->x58->x1C(p->x2870);
    func_L00_0070EF18();
    func_L00_0072D0E8(p);
    p->x2882 = 0;
}

#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x1C];
    void (*x1C)(VObj *);
    s32 (*x20)(VObj *, s32, s32);
    s32 (*x24)(VObj *, s32, s32);
    u8 pad28[0x48 - 0x28];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0xF4 - 0x4C];
    char *(*xF4)(VObj *);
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
} Glob;

extern s32 gui_element_get_position_level(s32 handle, float *a, float *b);
extern s32 func_L00_0069D028(s32, s32);
extern void *func_L00_0070A0C8(void *arg0);
extern void *func_L00_0070A138(void *arg0);
extern s32 func_L00_0070B0F8(void);
extern void func_L00_0071B3C8(void *menu);
extern void func_L00_0071BE28(void *arg0, s32 arg1, u32 arg2);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern void func_L00_00728E70(void *arg0);
extern void func_L00_00741020(void *arg0, f32 x, f32 y);
extern void func_L00_007416D8(void *self, char *a1);
extern void func_L00_00741990(void *arg0);
extern s32 func_L00_007647B0(s32);

extern u8 D_00171DF5[];
extern u8 D_00220A20;
extern u8 D_00220A21;
extern Glob *mp_menu_manager;

// Builds the menu page: resets the labels and widgets, lends the stored player the page's settings and shows the preview.
void func_L00_00727D90(Obj *p) {
    f32 x;
    f32 y;

    func_L00_0071BE28(p, 0x2A, 0xFFFFFFFF);
    func_L00_0071BEB8(p, 0x46, 1, 0x26, 0x25);
    func_L00_0069D028(p->x240 | 0x2E, 0);
    func_L00_0069D028(p->x240 | 0x2D, 0);
    func_L00_0069D028(p->x240 | 0x1E, 0);
    func_L00_0069D028(p->x240 | 0x1F, 0);
    func_L00_0069D028(p->x240 | 0x1D, 0);
    func_L00_0069D028(p->x240 | 0xB, 0);
    func_L00_0069D028(p->x240 | 0xC, 0);
    func_L00_0069D028(p->x240 | 0xA, 0);
    func_L00_0071B3C8(p);
    func_L00_007647B0(0xAC);
    p->xB0->x58->x20(p->xB0, 1, 0);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xC8->x58->x20(p->xC8, 2, 0);
    p->xCC->x58->x20(p->xCC, 2, 0);
    p->xD0->x58->x24(p->xD0, 4, 0);
    p->xD4->x58->x24(p->xD4, 4, 0);
    p->xD8->x58->x20(p->xD8, 2, 0);
    if (D_00171DF5[0] == 5) {
        p->xE4->x58->x48(p->xE4, 0.9f, 0.9f);
    }
    D_00220A20 = 1;
    D_00220A21 = 1;
    func_L00_0070A0C8(p->xB4);
    func_L00_0070A138(0);
    p->x2870 = mp_menu_manager->xB4;
    p->x2874 = p->x2870->xA8;
    p->x2875 = p->x2870->xA9;
    p->x2878 = p->x2870->x250;
    p->x287C = p->x2870->x254;
    p->x2870->xA8 = p->xA8;
    {
        u8 t = p->xA9;
        p->x2870->xA9 = t;
    }
    p->x2870->x264 = 0;
    p->x2870->x58->x13C(p->x2870);
    gui_element_get_position_level(p->x240 | 2, &x, &y);
    func_L00_00741020(p->x2870, x, y);
    func_L00_007416D8(p->x2870, p->xD4->x58->xF4(p->xD4));
    p->x2870->x350 = 0x3F;
    func_L00_00741990(p->x2870);
    p->x2880 = 0;
    p->x2881 = 0;
    p->x2870->x58->x1C(p->x2870);
    func_L00_0070B0F8();
    func_L00_00728E70(p);
    p->x2882 = 0;
}

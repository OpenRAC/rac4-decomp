#include "common.h"

typedef struct Page {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    u8 pad1C[0x48];
} Page;

extern Page D_0030EAA0[];
extern s32 D_00221920;
extern s32 D_003D2738[];
extern u8 D_001CDDF0[];
extern u8 D_001CDAB8[];
extern char D_0021FA90[];
extern s32 func_00505B20(void);
extern void func_00501638(s32 *, s32, s32);
extern void func_00505B70(s32, s32);
extern s32 func_00497848(s32);
extern void func_00501730(s32 *, s32, f32);
extern s32 func_004A1A60(s32 *, s32);
extern char *func_0045E038(s32);
extern s32 func_00505238(s32, char *);
extern s32 func_005061D8(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00505040(s32, s32);
extern s32 func_00506408(s32, s32, s32, f32);
extern s32 func_005054F8(s32, s32);
extern s32 func_00499CA0(void *, s32);
extern s32 func_00506120(s32, s32);
extern void func_0049C248(s32, s32);

// Sets up a save-screen page: title texts, widget states and images.
// When the page field at 0x4 is negative it also sets one more image and
// clears two labels.
void func_004CC450(void)
{
    s32 ctx = func_00505B20();
    Page *p = &D_0030EAA0[ctx];
    s32 i;

    func_00501638(&D_00221920, 0x22, -1);
    func_00505B70(0xF, D_00221920);
    func_00501730(&D_00221920, -1, func_00497848(ctx));
    func_00505238(func_004A1A60(&D_00221920, 0x24), func_0045E038(0x2350));
    func_00505238(func_004A1A60(&D_00221920, 0x23), func_0045E038(0x237A));
    func_005061D8(func_004A1A60(&D_00221920, 0x26), 1, 1, 1, 0, 0, 0, 0, 0);
    func_00505040(func_004A1A60(&D_00221920, 0x26), 1);
    func_00506408(func_004A1A60(&D_00221920, 0x26), 0xB4, 10, 0.00031f);
    for (i = 0; i < 12; i++) {
        func_00505040(func_004A1A60(&D_00221920, D_003D2738[i]), 1);
    }
    func_005054F8(func_004A1A60(&D_00221920, 0x10), 1);
    p->x10 = func_00499CA0(D_001CDDF0 + 0xB8, -1);
    func_00506120(func_004A1A60(&D_00221920, 0x10), p->x10);
    func_005054F8(func_004A1A60(&D_00221920, 0xF), 1);
    if (p->x4 < 0) {
        p->xC = func_00499CA0(D_001CDDF0, -1);
        func_00506120(func_004A1A60(&D_00221920, 0xF), p->xC);
        func_0049C248(ctx, 0);
        func_00505238(func_004A1A60(&D_00221920, 0x25), D_0021FA90);
        func_00505238(func_004A1A60(&D_00221920, 0x26), D_0021FA90);
    }
    p->x14 = func_00499CA0(D_001CDAB8 + 8, -1);
    func_005054F8(func_004A1A60(&D_00221920, 1), 1);
    func_00506120(func_004A1A60(&D_00221920, 1), p->x14);
    p->x18 = func_00499CA0(D_001CDAB8, -1);
    func_005054F8(func_004A1A60(&D_00221920, 0xE), 1);
    func_00506120(func_004A1A60(&D_00221920, 0xE), p->x18);
}

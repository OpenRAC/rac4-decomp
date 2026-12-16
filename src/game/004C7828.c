#include "common.h"

typedef struct Page {
    u8 pad0[0xB20];
    s32 xB20;
    u8 padB24[0x4];
    s32 xB28;
    u8 padB2C[0x4];
} Page;

typedef struct Colour {
    u8 pad0[0x8];
    s32 x8;
    u32 xC;
} Colour;

extern Page D_0030B9D8[];
extern s32 D_002218C8;
extern char D_0030B960[];
extern char D_0021F9F0[];
extern u8 D_001CDAC0[];
extern s32 func_00505B20(void);
extern void func_00501638(s32 *, s32, s32);
extern void func_00505B70(s32, s32);
extern char *func_0045E038(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_00505238(s32, char *);
extern void func_00505328(s32, u32);
extern s32 func_00504F68(s32, s32);
extern Colour *func_004FBF78(s32);
extern s32 func_005054F8(s32, s32);
extern s32 func_005061D8(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00505040(s32, s32);
extern s32 func_00506408(s32, s32, s32, f32);
extern void func_004C7E90(void);
extern s32 func_00499CA0(void *, s32);
extern s32 func_00506120(s32, s32);

// Sets up a save-screen page: its title, labels, colours and widget states,
// four coloured icons and two images.
void func_004C7828(void)
{
    s32 ctx = func_00505B20();
    Page *p = &D_0030B9D8[ctx];
    Colour *c;

    func_00501638(&D_002218C8, 0x2F, -1);
    func_00505B70(0xF, D_002218C8);
    func_0011D920(D_0030B960, D_0021F9F0, func_0045E038(0x2EE9), func_0045E038(0x2350), func_0045E038(0x234F));
    func_00505238(func_004A1A60(&D_002218C8, 0x2C), D_0030B960);
    func_00505328(func_004A1A60(&D_002218C8, 0x2C), 0x80D0D0D0);
    func_00505238(func_004A1A60(&D_002218C8, 0x21), func_0045E038(0x3009));
    func_00505238(func_004A1A60(&D_002218C8, 0x1F), func_0045E038(0x300A));
    func_00505238(func_004A1A60(&D_002218C8, 0x22), func_0045E038(0x300B));
    func_00505238(func_004A1A60(&D_002218C8, 0x1D), func_0045E038(0x305A));
    func_00505328(func_004A1A60(&D_002218C8, 0x22), 0x80D0D0D0);
    func_00505328(func_004A1A60(&D_002218C8, 0x1D), 0x80D0D0D0);
    func_00504F68(func_004A1A60(&D_002218C8, 0x10), 0);
    func_00504F68(func_004A1A60(&D_002218C8, 0x11), 0);
    func_00504F68(func_004A1A60(&D_002218C8, 0x12), 0);
    func_00505238(func_004A1A60(&D_002218C8, 0x2B), func_0045E038(0x300C));
    func_00505238(func_004A1A60(&D_002218C8, 0x23), func_0045E038(0x300D));
    func_00505238(func_004A1A60(&D_002218C8, 0x27), func_0045E038(0x2F07));
    func_00505238(func_004A1A60(&D_002218C8, 0x25), func_0045E038(0x2F08));
    func_00505238(func_004A1A60(&D_002218C8, 0x2E), func_0045E038(0x2F18));
    func_00505328(func_004A1A60(&D_002218C8, 0x2B), 0x80D0D0D0);
    func_00505328(func_004A1A60(&D_002218C8, 0x27), 0x80D0D0D0);
    func_00505328(func_004A1A60(&D_002218C8, 0x25), 0x80D0D0D0);
    func_00505328(func_004A1A60(&D_002218C8, 0x23), 0x80D0D0D0);
    func_00505328(func_004A1A60(&D_002218C8, 0x2E), 0x80D0D0D0);
    c = func_004FBF78(7);
    func_005054F8(func_004A1A60(&D_002218C8, 0x13), c->x8);
    func_00505328(func_004A1A60(&D_002218C8, 0x13), c->xC);
    c = func_004FBF78(8);
    func_005054F8(func_004A1A60(&D_002218C8, 0x14), c->x8);
    func_00505328(func_004A1A60(&D_002218C8, 0x14), c->xC);
    c = func_004FBF78(9);
    func_005054F8(func_004A1A60(&D_002218C8, 0x15), c->x8);
    func_00505328(func_004A1A60(&D_002218C8, 0x15), c->xC);
    c = func_004FBF78(10);
    func_005054F8(func_004A1A60(&D_002218C8, 0x16), c->x8);
    func_00505328(func_004A1A60(&D_002218C8, 0x16), c->xC);
    func_005061D8(func_004A1A60(&D_002218C8, 0x30), 1, 1, 1, 0, 0, 0, 0, 0);
    func_00505040(func_004A1A60(&D_002218C8, 0x30), 1);
    func_00506408(func_004A1A60(&D_002218C8, 0x30), 0xB4, 10, 0.00031f);
    func_004C7E90();
    func_00504F68(func_004A1A60(&D_002218C8, 0x30), 0);
    func_00504F68(func_004A1A60(&D_002218C8, 0x28), 0);
    func_00504F68(func_004A1A60(&D_002218C8, 0x20), 0);
    p->xB20 = func_00499CA0(D_001CDAC0, -1);
    func_005054F8(func_004A1A60(&D_002218C8, 0xC), 1);
    func_00506120(func_004A1A60(&D_002218C8, 0xC), p->xB20);
    p->xB28 = func_00499CA0(D_001CDAC0 - 8, -1);
    func_005054F8(func_004A1A60(&D_002218C8, 0xD), 1);
    func_00506120(func_004A1A60(&D_002218C8, 0xD), p->xB28);
    func_00505238(func_004A1A60(&D_002218C8, 0x34), func_0045E038(0x350F));
    func_00505238(func_004A1A60(&D_002218C8, 0x35), func_0045E038(0x350E));
}

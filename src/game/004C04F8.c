#include "common.h"

typedef struct Entry {
    u8 x0;
    u8 x1;
    u8 pad2[0x2];
    s32 id;
} Entry;

typedef struct Page {
    u8 pad0[0x14];
    s32 image;
    s32 frame;
    u8 pad1C[0x23C];
} Page;

typedef struct Level {
    u8 pad0[0x8];
    s32 name;
} Level;

typedef struct Colour {
    s32 x0;
    s32 x4;
    s32 x8;
    u32 xC;
    u8 pad10[0x10];
} Colour;

extern Page D_0030B358[];
extern s32 D_00221860;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern s32 D_00171B4C[];
s32 D_0021F930 = 1;
extern char D_0030B268[];
extern char D_0030B280[];
extern char D_0030B208[];
extern char D_0030B238[];
extern char D_0030B298[];
extern char D_0030B2C8[];
extern char D_0030B2F8[];
extern char D_0030B328[];
extern char D_0021F968[];
extern char D_0021F970[];
char D_00221850[8] = "";
char D_00221858[8] = "";
extern u8 D_001CDA28[];
extern u8 D_001CE3E8[];
extern u8 D_001CDCD0[];
extern s32 func_00505B20(void);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_00504F68(s32, s32);
extern s32 func_00505238(s32, char *);
extern s32 func_005054F8(s32, s32);
extern s32 func_00505328(s32, u32);
extern void func_004979A8(char *, s32, s32);
extern s32 func_004BF188(s32);
extern char *func_0045E038(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_004BF210(s32, s32 *, s32 *);
extern s32 func_004C12F0(s32);
extern void func_00498C98(Colour *);
extern s32 func_0054AAD8(s32);
extern Level *func_0054A980(s32);
extern s32 func_004FC2C0(s32);
extern s32 func_004C0F78(s32);
extern s32 func_004C0E80(s32);
extern void func_00499CE0(s32);
extern s32 func_004BF2C0(s32);
extern s32 func_00499CA0(void *, s32);
extern s32 func_00506120(s32, s32);
extern s32 func_004BF110(s32);

static inline s32 slotCount(s32 kind)
{
    return (kind != 15 && kind != 35) ? 15 : 0;
}

// Fills an info panel for entry e. When e->x0 is set it shows two
// formatted numbers and an optional pair of counts; otherwise a level name,
// a slot count and an optional extra line. Then it sets two images and
// stores func_0054AAD8(1) in D_0021F930.
void func_004C04F8(Entry *e)
{
    s32 ctx = func_00505B20();
    Page *p = &D_0030B358[ctx];
    s32 kind = 1;
    Colour c;
    s32 a;
    s32 b;
    s32 n;
    s32 m;
    Level *info;

    if (D_0021EDD4 == 0 && D_0021EDD8 == 1) {
        kind = 21;
    }
    if (e->x0) {
        func_00504F68(func_004A1A60(&D_00221860, 0x18), 1);
        func_00504F68(func_004A1A60(&D_00221860, 0x24), 0);
        func_004979A8(D_0030B268, D_00171B4C[0], 0);
        func_004979A8(D_0030B280, func_004BF188(e->id), 0);
        func_0011D920(D_0030B208, func_0045E038(0x2EF6), D_0030B268);
        func_0011D920(D_0030B238, func_0045E038(0x2EF6), D_0030B280);
        func_00505238(func_004A1A60(&D_00221860, 0x1D), D_0030B208);
        func_00505238(func_004A1A60(&D_00221860, 0x21), D_0030B238);
        a = 0;
        b = 0;
        func_004BF210(e->id, &a, &b);
        if (a > 0) {
            n = func_004C12F0(b);
            func_0011D920(D_0030B298, D_0021F968, n);
            func_0011D920(D_0030B2C8, D_0021F968, a);
            func_00505238(func_004A1A60(&D_00221860, 0x1F), D_0030B298);
            func_00505238(func_004A1A60(&D_00221860, 0x23), D_0030B2C8);
            c.x0 = 0;
            c.x4 = b;
            func_00498C98(&c);
            func_005054F8(func_004A1A60(&D_00221860, 0x1E), c.x8);
            func_005054F8(func_004A1A60(&D_00221860, 0x22), c.x8);
            func_00505328(func_004A1A60(&D_00221860, 0x1E), c.xC);
            func_00505328(func_004A1A60(&D_00221860, 0x22), c.xC);
            func_00504F68(func_004A1A60(&D_00221860, 0x1E), 1);
            func_00504F68(func_004A1A60(&D_00221860, 0x1F), 1);
            func_00504F68(func_004A1A60(&D_00221860, 0x22), 1);
            func_00504F68(func_004A1A60(&D_00221860, 0x23), 1);
        } else {
            func_00504F68(func_004A1A60(&D_00221860, 0x1E), 0);
            func_00504F68(func_004A1A60(&D_00221860, 0x1F), 0);
            func_00504F68(func_004A1A60(&D_00221860, 0x22), 0);
            func_00504F68(func_004A1A60(&D_00221860, 0x23), 0);
        }
        func_00504F68(func_004A1A60(&D_00221860, 0x13), 0);
    } else {
        func_00504F68(func_004A1A60(&D_00221860, 0x18), 0);
        func_00504F68(func_004A1A60(&D_00221860, 0x24), 1);
        info = func_0054A980(func_0054AAD8(kind));
        func_00505238(func_004A1A60(&D_00221860, 0x25), func_0045E038(info->name));
        if (e->id == 0) {
            func_0011D920(D_0030B2F8, func_0045E038(0x2EEA), func_004FC2C0(kind), slotCount(kind));
            func_00505238(func_004A1A60(&D_00221860, 0x27), D_0030B2F8);
            func_00504F68(func_004A1A60(&D_00221860, 0x27), 1);
        } else {
            func_00504F68(func_004A1A60(&D_00221860, 0x27), 0);
        }
        if (e->x1) {
            func_00505238(func_004A1A60(&D_00221860, 0x28), func_0045E038(0x3480));
            func_00504F68(func_004A1A60(&D_00221860, 0x28), 1);
            n = func_004C0F78(e->id);
            if (n > 0) {
                m = func_004C0E80(e->id);
                func_0011D920(D_00221850, D_0021F970, m);
                func_0011D920(D_00221858, D_0021F970, n);
                func_0011D920(D_0030B328, func_0045E038(0x2EF7), D_00221850, D_00221858);
                func_00505238(func_004A1A60(&D_00221860, 0x26), D_0030B328);
                func_00504F68(func_004A1A60(&D_00221860, 0x26), 1);
            } else {
                func_00504F68(func_004A1A60(&D_00221860, 0x26), 0);
            }
        } else {
            func_00504F68(func_004A1A60(&D_00221860, 0x28), 0);
            func_00504F68(func_004A1A60(&D_00221860, 0x26), 0);
        }
        func_00504F68(func_004A1A60(&D_00221860, 0x13), 1);
    }
    if (p->image) {
        func_00499CE0(p->image);
    }
    if (e->id == 0) {
        p->image = func_00499CA0(D_001CDA28 + e->id % 20 * 8, -1);
    } else {
        p->image = func_00499CA0(D_001CE3E8 + func_004BF2C0(e->id) * 8, -1);
    }
    func_00506120(func_004A1A60(&D_00221860, 9), p->image);
    if (p->frame) {
        func_00499CE0(p->frame);
    }
    p->frame = func_00499CA0(D_001CDCD0, -1);
    func_00506120(func_004A1A60(&D_00221860, 0xB), p->frame);
    func_00505238(func_004A1A60(&D_00221860, 0x13), func_0045E038(func_004BF110(e->id)));
    func_00504F68(func_004A1A60(&D_00221860, 0xD), 0);
    func_00504F68(func_004A1A60(&D_00221860, 0xE), 0);
    func_00504F68(func_004A1A60(&D_00221860, 0xF), 0);
    func_00504F68(func_004A1A60(&D_00221860, 0x16), 0);
    func_00504F68(func_004A1A60(&D_00221860, 0x15), 0);
    func_00504F68(func_004A1A60(&D_00221860, 0x14), 0);
    D_0021F930 = func_0054AAD8(1);
}

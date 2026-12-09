#include "common.h"

typedef struct Type2 {
    s32 f0;
    s32 f4;
    char f8[0x14];
    void (*f1C)(struct Type2 *);
    s32 f20;
} Type2;

typedef struct {
    char p0[0x80];
    s32 f80;
    s32 f84;
    Type2 f88[6];
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
} Type3;

extern s32 func_0045E038(s32);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_00504F68(u32 id, s32 enabled);
extern s32 func_00505238(s32 handle, u32 value);
extern s32 func_00505328(s32 handle, u32 value);

extern Type3 D_003D1C48[];
extern s32 D_221748;
extern Type1 D_3096A8;

/* Adds a menu entry to D_3096A8, configures its UI widgets, and invokes its callback. */
void func_004B41F8(s32 arg0, void (*arg1)(Type2 *), s32 arg2, s32 arg3) {
    s32 idx;
    Type2 *e;

    idx = D_3096A8.f84;
    D_3096A8.f84 = idx + 1;
    e = &D_3096A8.f88[idx];
    e->f4 = arg0;
    e->f1C = arg1;
    e->f20 = arg2;
    e->f0 = 0;
    e->f8[0] = 0;
    func_00504F68(func_004A1A60(&D_221748, D_003D1C48[idx].f4), 1);
    func_00504F68(func_004A1A60(&D_221748, D_003D1C48[idx].f0), 1);
    func_00505238(func_004A1A60(&D_221748, D_003D1C48[idx].f0), func_0045E038(arg3));
    func_00505238(func_004A1A60(&D_221748, D_003D1C48[idx].f4), (u32)D_3096A8.f88[idx].f8);
    func_00505328(func_004A1A60(&D_221748, D_003D1C48[idx].f4), 0x80404040);
    if (e->f1C != 0) {
        e->f1C(e);
    }
}

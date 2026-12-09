#include "common.h"

/* Clear two menu flags, run the widget vcall at 0x2A8, copy four fields into it, then update it. */
typedef struct {
    u8 pad[0x140];
    void (*f140)(void *);
} Type2;

typedef struct {
    u8 pad[0x58];
    Type2 *f58;
    u8 pad2[0x4C];
    u8 fA8;
    u8 fA9;
    u8 pad3[0x1A6];
    s32 f250;
    s32 f254;
} Type3;

typedef struct {
    u8 pad[0x2A8];
    Type3 *f2A8;
    u8 f2AC;
    u8 f2AD;
    u8 pad2[2];
    s32 f2B0;
    s32 f2B4;
} Type1;

extern void func_0071BE80(s32);
extern void func_L00_0071B478(Type1 *arg0);
extern s8 D_00220A20;
extern s8 D_00220A21;

void func_L00_00759198(Type1 *arg0) {
    u8 a;
    u8 b;

    D_00220A21 = 0;
    D_00220A20 = 0;
    arg0->f2A8->f58->f140(arg0->f2A8);
    a = arg0->f2AC;
    arg0->f2A8->fA8 = a;
    b = arg0->f2AD;
    arg0->f2A8->fA9 = b;
    arg0->f2A8->f250 = arg0->f2B0;
    arg0->f2A8->f254 = arg0->f2B4;
    func_L00_0071B478(arg0);
    func_0071BE80(arg0);
}

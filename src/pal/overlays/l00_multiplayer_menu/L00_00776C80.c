#include "common.h"

typedef struct Req {
    u16 x0;
    u8 pad2[0x16];
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
} Req;

typedef struct Obj {
    u8 x0;
    u8 pad1[7];
    u8 x8;
    u8 pad9[3];
    s32 xC;
    u8 pad10[0x4C];
    s32 x5C;
    s32 x60;
    s32 x64;
} Obj;

extern u16 D_002218F8[];
extern u8 D_0015D2A0[];

s32 func_0012E370(void);
long func_0012FEB0(s32, long);
s32 func_01ED8078(void *, void *, s32);
void func_0015B558(s32);
s32 func_0015B568(void);

s32 func_L00_00776C80(Obj *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Req r;
    s32 ok = 1;

    if (arg0->x0 != 0) {
        arg0->x60 = arg2;
        arg0->x5C = arg1;
        r.x0 = D_002218F8[0];
        arg0->x8 = 1;
        r.x18 = arg1;
        r.x1C = arg2;
        r.x20 = arg3;
        r.x24 = arg0->x64;
        arg0->xC = func_0012FEB0(func_0012E370(), 0x24000);
        func_0015B558(func_01ED8078(&r, D_0015D2A0, 0));
        if (func_0015B568() != 0) {
            ok = 0;
        }
    }
    return ok;
}

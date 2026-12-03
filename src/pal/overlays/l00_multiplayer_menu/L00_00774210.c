#include "common.h"
#include "pal/global_002234A4.h"

typedef struct Ctx {
    u8 pad0[0x10];
    s32 x10;
    s32 x14;
    u8 pad18[0x30];
    u8 *x48;
} Ctx;

extern void func_00161128(s32);
extern void func_00161340(s32);

#define TAIL c->x10 = arg0; if (c->x14 == 0) { c->x14 = arg0; }
void func_L00_00774210(s32 arg0) {
    Ctx *c;
    u8 *p;
    s32 r;

    c = D_002234A4;
    r = *(s32 *)((u8 *)arg0 + 0x18);
    p = c->x48;
    if (r != 0) {
        switch (r) {
        case -0x3CF:
            arg0 = 0x35;
            TAIL;
            break;
        case -0x3C7:
            arg0 = 3;
            TAIL;
            break;
        default:
            arg0 = 0x34;
            TAIL;
            break;
        }
    } else {
        func_00161128(*(s32 *)((u8 *)arg0 + 0x1C));
        func_00161340(1);
    }
    p[1] = 0;
}

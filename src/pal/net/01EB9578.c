/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u8 b[8]; } A8;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    char _p14[0x14];
    A8 f28;
    s32 f30;
    char _p34[0x1C];
} Ent_50;

typedef struct {
    s32 f0;
    char _p4[0x180];
    Ent_50 *f184;
} Ctx;

extern s32 func_01EBE1B8(s32, s32, A8 *, s32 *);
extern s32 func_01EB9820(char *p, s32 target);
extern void func_01EBE4D8();
extern s32 func_01EBB0E0(s32, s32, s32, s32);

/* Records the peer address of handle h in its slot, then closes the duplicate handle or reports the slot. */
void func_01EB9578(Ctx *c, s32 h, s32 arg2)
{
    A8 a;
    s32 port;
    s32 i;

    if (func_01EBE1B8(c->f0, h, &a, &port) != 0) {
        return;
    }
    i = func_01EB9820((char *)c, h);
    if (i == 0xFFFE) {
        func_01EBE4D8(c->f0, h);
        return;
    }
    if (h == c->f184[i].f4) {
        c->f184[i].f28 = a;
        c->f184[i].f30 = port;
        if (c->f184[i].f8 != 0) {
            func_01EBE4D8(c->f0, h);
            c->f184[i].f4 = 0;
            c->f184[i].fC = 0;
        } else {
            func_01EBB0E0((s32)c, h, 2, arg2);
        }
    } else if (h == c->f184[i].f8) {
        c->f184[i].f28 = a;
        c->f184[i].f30 = port;
        if (c->f184[i].f4 == 0) {
            func_01EBB0E0((s32)c, h, 2, arg2);
        } else {
            func_01EBE4D8(c->f0, h);
            c->f184[i].f8 = 0;
            c->f184[i].f10 = 0;
        }
    }
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 f4; } A8;
typedef struct { s32 a, b; } P8;
typedef struct { char _p0[0x3C]; s32 f3C; char _p40[4]; void *f44; void *f48; } Obj;
extern s32 func_01EC2700(Obj *o, A8 addr, s32 a, void *b);
extern void func_01EC2928(void *o, s32 a1, P8 p, s32 a3);
/* Stores the callback and its context, then starts the request with func_01EC2928 as handler. */
s32 func_01EC2868(Obj *o, A8 addr, s32 a, void *cb, void *ctx) {
    if (o == 0) {
        return 2;
    }
    if (o->f3C != 0) {
        return 0xD6DA;
    }
    o->f44 = cb;
    o->f48 = ctx;
    return func_01EC2700(o, addr, a, func_01EC2928);
}

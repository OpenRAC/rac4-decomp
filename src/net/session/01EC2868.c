/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 f4; } A8;
typedef struct { s32 a, b; } P8;
typedef struct { char _p0[0x3C]; s32 f3C; char _p40[4]; void *f44; void *f48; } Obj;
extern s32 func_01EC2700(Obj *o, A8 addr, s32 a, void *b);
extern void func_01EC2928(void *o, s32 a1, P8 p, s32 a3);
/* Stores the callback and its context, then starts the query with func_01EC2928 as handler. */
s32 func_01EC2868(Obj *query, A8 addr, s32 port, void *callback, void *context) {
    if (query == 0) {
        return 2;
    }
    if (query->f3C != 0) {
        return 0xD6DA;
    }
    query->f44 = callback;
    query->f48 = context;
    return func_01EC2700(query, addr, port, func_01EC2928);
}

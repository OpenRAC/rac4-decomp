/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct { char _p0[0x10]; s32 f10; s32 f14; char _p18[8]; void *f20; s32 f24; void *f28; s32 f2C; } Query;
typedef struct Obj Obj;
typedef struct { char _p0[0x58]; void (*f58)(Obj *, Query *); } VT;
struct Obj { VT *vt; };
extern void *func_0011A518(void *, s32, u32);

// Runs the object's query (virtual slot 0x58) for (a, b) and copies four result words out; returns 1.
s32 func_01EE54BC(Obj *o, s32 a, s32 b, void **p28, s32 *p2C, void **p20, s32 *p24) {
    Query q;
    func_0011A518(&q, 0, sizeof(q));
    q.f14 = b;
    q.f10 = a;
    o->vt->f58(o, &q);
    *p2C = q.f2C;
    *p28 = q.f28;
    *p24 = q.f24;
    *p20 = q.f20;
    return 1;
}

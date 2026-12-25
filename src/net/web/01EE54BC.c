/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct { char _p0[0x10]; s32 f10; s32 f14; char _p18[8]; void *f20; s32 f24; void *f28; s32 f2C; } Query;
typedef struct Obj Obj;
typedef struct { char _p0[0x58]; void (*f58)(Obj *, Query *); } VT;
struct Obj { VT *vt; };
extern void *libc_memset(void *, s32, u32);

// Runs the object's query (virtual slot 0x58) for (a, b) and copies four result words out; returns 1.
s32 func_01EE54BC(Obj *object, s32 a, s32 b, void **p28, s32 *p2C, void **p20, s32 *p24) {
    Query query;
    libc_memset(&query, 0, sizeof(query));
    query.f14 = b;
    query.f10 = a;
    object->vt->f58(object, &query);
    *p2C = query.f2C;
    *p28 = query.f28;
    *p24 = query.f24;
    *p20 = query.f20;
    return 1;
}

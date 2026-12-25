/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct { s32 f0; char _p4[0xC]; s32 f10; s32 f14; s32 f18; s32 f1C; void *f20; s32 f24; char _p28[8]; } Query;
typedef struct Obj Obj;
typedef struct { char _p0[0x58]; void (*f58)(Obj *, Query *); } VT;
struct Obj { VT *vt; };
extern void *libc_memset(void *, s32, u32);
/* queries the object with (a, b) in f10/f14 and returns the two result words */
s32 func_01EE5390(Obj *object, s32 a, s32 b, void **p20, s32 *p24) {
    Query query;
    libc_memset(&query, 0, sizeof(query));
    query.f14 = b;
    query.f10 = a;
    object->vt->f58(object, &query);
    *p24 = query.f24;
    *p20 = query.f20;
    return 0;
}

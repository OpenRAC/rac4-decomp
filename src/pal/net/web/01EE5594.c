/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"

typedef struct { s32 f0; char _p4[0x1C]; s32 f20; s32 f24; char _p28[8]; } Query;
typedef struct Obj Obj;
typedef struct Sub Sub;
typedef struct { char _p0[0x2C]; void (*f2C)(Sub *, s32, s32, void *); } SubVT;
struct Sub { char _p0[8]; SubVT *f8; };
typedef struct { char _p0[0x58]; void (*f58)(Obj *, Query *); } VT;
struct Obj { VT *vt; char _p4[0x1C]; Sub *f20; char _p24[0x8AA0]; s32 f8AC4; s32 f8AC8; Query f8ACC; s32 f8AFC[0x400]; };
extern void *libc_memset(void *, s32, u32);
extern void (*D_0016E40C)(s32 *);
extern void func_01EEBEA4__pal(Obj *, s32);

// Resets the object's query block, runs the query (virtual slot 0x58), hands its two result words to the sub-object and signals state 8.
void func_01EE5594__pal(Obj *o) {
    s32 out[4];
    o->f8AFC[0x400] = 0;
    libc_memset(&o->f8ACC, 0, sizeof(Query));
    D_0016E40C(&o->f8AC4);
    o->f8ACC.f0 = 3;
    o->f8AC8 = 3;
    o->vt->f58(o, &o->f8ACC);
    o->f20->f8->f2C(o->f20, o->f8ACC.f20, o->f8ACC.f24, out);
    func_01EEBEA4__pal(o, 8);
}

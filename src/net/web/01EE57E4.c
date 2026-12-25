/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct Obj Obj;
typedef struct Sub Sub;
typedef struct { char _p0[0x2C]; void (*f2C)(Sub *, s32, s32, void *); void (*f30)(Sub *, u8 *, s32, s32 *, s32 *); } SubVT;
struct Sub { char _p0[8]; SubVT *f8; };
typedef struct { char _p0[0x60]; void (*f60)(Obj *, u8 *, s32, s32 *, s32 *); } VT;
struct Obj { VT *vt; char _p4[0x1C]; Sub *f20; char _p24[0x8AA0]; s32 f8AC4; s32 f8AC8; };
typedef struct { s32 outData; s32 inLen; s32 outLen; s32 status; } Io;
extern void *libc_memset(void *, s32, u32);
extern void func_01EEBEA4(Obj *, s32);

// Reads a block from the sub-object into a local buffer, lets the object transform it (virtual slot 0x60) and hands the result back to the sub-object; signals state 10 when the object is in state 0x20.
void func_01EE57E4(Obj *o) {
    s32 out[4];
    u8 buf[0x8000];
    Io io;

    libc_memset(buf, 0, sizeof(buf));
    io.inLen = 0;
    io.status = 0;
    if (o->f8AC8 != 0x20) {
        o->f20->f8->f30(o->f20, buf, sizeof(buf), &io.inLen, &io.status);
        o->vt->f60(o, buf, io.inLen, &io.outData, &io.outLen);
        if (io.outLen > 0) {
            o->f20->f8->f2C(o->f20, io.outData, io.outLen, out);
        }
        libc_memset(buf, 0, sizeof(buf));
        io.inLen = 0;
    } else {
        func_01EEBEA4(o, 10);
    }
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* PAL near miss. BYTES 4/252 (2 words differ).
 * Check: python3 tools/check_func.py --version pal func_01EEA9A8 nonmatching/pal/net/func_01EEA9A8.c --diff */
#include "network_diagnostic.h"

typedef struct Obj Obj;
typedef struct Sub Sub;
typedef struct Conn Conn;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Reply;

typedef struct {
    s32 f0;
    s32 f4;
} Flag;

typedef struct {
    u8 pad0[0x18];
    s32 (*f18)(Conn *, s32, Reply *);
} ConnVt;

struct Conn {
    ConnVt *vt;
};

typedef struct {
    u8 pad0[0x30];
    s32 (*f30)(Sub *, s32, s32, s32 *, s32 *);
} SubVt;

struct Sub {
    u8 pad0[8];
    SubVt *vt;
};

struct Obj {
    void *vt;
    u8 pad4[0x1C];
    Sub *f20;
    u8 pad24[8];
    s32 f2C;
    s32 f30;
    u8 pad34[0x8ABC - 0x34];
    Conn *f8ABC;
    s32 f8AC0;
};

extern char D_0019B870[];
extern void func_01EED528(s32);
extern void func_01EEAAA4(Obj *, s32, s32, s32);

/* Hands the next piece of the reply to the stream and adds the bytes it took; returns nonzero at the end. */
s32 func_01EEA9A8(Obj *o)
{
    Flag done;
    Reply reply;
    Flag len;

    done.f0 = 0;
    if (o->f20 == 0) {
        func_01F0C090(D_0019B870, 0x228);
    }
    if (o->f8ABC == 0) {
        func_01F0C090(D_0019B870, 0x22C);
        return done.f0;
    }
    reply.f0 = 0;
    reply.f4 = 0;
    if (o->f8ABC->vt->f18(o->f8ABC, o->f8AC0, &reply)) {
        len.f0 = 0;
        if (reply.f4 == 0) {
            done.f0 = 1;
        } else if (!(o->f30 ? o->f20->vt->f30(o->f20, reply.f0, reply.f4, &len.f0, &done.f0)
                                   : o->f20->vt->f30(o->f20, reply.f0, reply.f4, &len.f0, &done.f0))) {
            func_01EED528(0x15);
        } else if (len.f0) {
            func_01EEAAA4(o, reply.f8, reply.f0, len.f0);
        }
    }
    return done.f0;
}

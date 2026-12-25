/* Not matching yet: SIZE ours 248 / disc 252 (tools/try_func.py func_01EEA9A8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0, f4, f8;
    s32 fC;
} Message;

typedef struct Source Source;

typedef struct {
    u8 pad0[0x18];
    s32 (*f18)(Source *, s32, Message *);
} SourceOps;

struct Source {
    SourceOps *f0;
};

typedef struct Sink Sink;

typedef struct {
    u8 pad0[0x30];
    s32 (*f30)(Sink *, s32, s32, s32 *, s32 *);
} SinkOps;

struct Sink {
    u8 pad0[8];
    SinkOps *f8;
};

typedef struct {
    u8 pad0[0x20];
    Sink *f20;
    u8 pad24[0xC];
    s32 f30;
    u8 pad34[0x8ABC - 0x34];
    Source *f8ABC;
    s32 f8AC0;
} Obj;

extern char D_0019B870[];
extern void func_01F0C090(const char *, s32);
extern void func_01EED528(s32);
extern void func_01EEAAA4(Obj *, s32, s32, s32);

/* Takes the next message from the source and hands it on; the result is set when an empty one came. */
s32 func_01EEA9A8(Obj *obj) {
    s32 done = 0;
    Message message;
    s32 target;

    if (obj->f20 == NULL) {
        func_01F0C090(D_0019B870, 0x228);
    }
    if (obj->f8ABC == NULL) {
        func_01F0C090(D_0019B870, 0x22C);
    } else {
        message.f0 = 0;
        message.f4 = 0;
        if (obj->f8ABC->f0->f18(obj->f8ABC, obj->f8AC0, &message)) {
            target = 0;
            if (message.f4 == 0) {
                done = 1;
            } else if (obj->f20->f8->f30(obj->f20, message.f0, message.f4, &target, &done) == 0) {
                func_01EED528(0x15);
            } else if (target != 0) {
                func_01EEAAA4(obj, message.f8, message.f0, target);
            }
        }
    }
    return done;
}

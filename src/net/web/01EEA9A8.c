/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-gcse */
#include "common.h"
#include "names/net.h"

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
extern void assert_fail(const char *, s32);
extern void func_01EED528(s32);
extern void func_01EEAAA4(Obj *, s32, s32, s32);

/* Takes the next message from the source and hands it to the sink; what the sink took is passed on, error 0x15 is raised if it
 * refuses. Returns 1 when the message was empty, else what the sink wrote. Only the first word of done is used. */
s32 func_01EEA9A8(Obj *obj) {
    s32 done[2];
    Message message;
    s32 taken;

    done[0] = 0;
    if (obj->f20 == NULL) {
        assert_fail(D_0019B870, 0x228);
    }
    if (obj->f8ABC == NULL) {
        assert_fail(D_0019B870, 0x22C);
    } else {
        message.f0 = 0;
        message.f4 = 0;
        if (obj->f8ABC->f0->f18(obj->f8ABC, obj->f8AC0, &message)) {
            taken = 0;
            if (message.f4 == 0) {
                done[0] = 1;
                /* FAKEMATCH: equal arms: the disc loads f30 in front of the call and does not use it. The test stays until the
                 * jump pass behind register allocation merges the two calls; that pass takes the branch and leaves the load. */
            } else if ((obj->f30 != 0 ? obj->f20->f8->f30(obj->f20, message.f0, message.f4, &taken, done)
                                      : obj->f20->f8->f30(obj->f20, message.f0, message.f4, &taken, done)) == 0) {
                func_01EED528(0x15);
            } else if (taken != 0) {
                func_01EEAAA4(obj, message.f8, message.f0, taken);
            }
        }
    }
    return done[0];
}

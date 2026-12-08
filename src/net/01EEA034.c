/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Handle Handle;
typedef struct {
    char _p0[0x1C];
    void (*f1C)(Handle *, s32, s32);
} HandleVt;
struct Handle {
    HandleVt *f0;
};

typedef struct Conn Conn;
typedef struct {
    char _p0[0x8];
    void (*f8)(Conn *, s32);
} ConnVt;
struct Conn {
    char _p0[0x8];
    ConnVt *f8;
};

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x1C];
    s32 f1C;
    Conn *f20;
    char _p24[0x8A98];
    Handle *f8ABC;
    s32 f8AC0;
};

extern void func_01EEB924(void *);
extern s32 func_01EEC498(void *);
extern void func_01EE9F5C(void *, s32);

/* Releases the handle at +0x8ABC and the connection at +0x20, clears +0x1C, and unless arg1 is set resets the state via func_01EE9F5C. */
void func_01EEA034(Type1 *arg0, s32 arg1) {
    if (arg0->f8ABC != 0) {
        arg0->f8ABC->f0->f1C(arg0->f8ABC, arg0->f8AC0, 0);
        arg0->f8ABC = 0;
        arg0->f8AC0 = 0;
    }
    func_01EEB924(arg0);
    if (arg0->f20 != 0) {
        arg0->f20->f8->f8(arg0->f20, 3);
        arg0->f20 = 0;
    }
    if (arg0->f1C != 0) {
        arg0->f1C = 0;
    }
    if (arg1 == 0) {
        func_01EE9F5C(arg0, func_01EEC498(arg0));
    }
}

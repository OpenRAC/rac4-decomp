/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct Obj Obj;
typedef struct {
    char _p0[0x40];
    void (*f40)(Obj *, s32);
} Vt;
struct Obj {
    char _p0[8];
    Vt *f8;
};

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x8];
    u8 f8;
    char _p9[0xF];
    s32 f18;
    s32 f1C;
    Obj *f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 f34[0x104];
    void *f138;
    char _p13C[0x55C];
    u8 f698[0x8004];
    s32 f869C;
    s32 f86A0;
};

extern void libc_memset(void *, s32, s32);
extern Obj *func_01EF4DDC(void *);
extern void func_01EEC484(void *, s32);
extern s32 func_01EEC498(void *);

/* Resets the connection state and buffers, creates the handler object if needed and hands it the current size. */
void func_01EE9F5C(Type1 *arg0, s32 arg1) {
    Obj *obj;

    arg0->f18 = 0;
    if (arg0->f1C != 0) {
        arg0->f1C = 0;
    }
    libc_memset(arg0->f698, 0, 0x8000);
    libc_memset(arg0->f34, 0, 0x101);
    arg0->f24 = 0;
    arg0->f8 = 0;
    arg0->f28 = 0;
    arg0->f2C = 0;
    arg0->f869C = 0;
    arg0->f30 = 0;
    arg0->f86A0 = 0;
    if (arg0->f138 != 0 && arg0->f20 == 0) {
        arg0->f20 = func_01EF4DDC(arg0->f138);
    }
    func_01EEC484(arg0, arg1);
    obj = arg0->f20;
    obj->f8->f40(obj, func_01EEC498(arg0));
}

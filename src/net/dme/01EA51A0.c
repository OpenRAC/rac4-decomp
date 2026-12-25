/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct Obj Obj;
typedef struct { Obj *obj; s32 f4; s32 f8; } Msg;
struct Obj {
    char _p0[0x450];
    s32 f450;
    char _p454[0x14];
    s32 f468;
};
typedef struct {
    char _p0[0x18];
    s32 (*f18)(Obj *);
    char _p1C[0x48];
    s32 (*f64)(Obj *, s32);
} Handler;

extern void *libc_memset(void *, s32, s32);
extern void (*D_00167F5C)(Msg *);
extern s32 D_00167F60;
extern Handler *D_00167F30;

/* Clears bit 0 of the object's flags and posts a message with the code, or passes the code to the handler table. */
void func_01EA51A0(u16 code, Obj *o) {
    Msg m;
    if (o == 0) {
        return;
    }
    if (o->f468 == 2) {
        o->f450 &= ~1;
        if (D_00167F5C != 0) {
            libc_memset(&m, 0, 0xC);
            m.obj = o;
            m.f4 = code;
            m.f8 = D_00167F60;
            D_00167F5C(&m);
        }
    } else if (D_00167F30 != 0) {
        if (D_00167F30->f18(o)) {
            D_00167F30->f64(o, code);
        }
    }
}

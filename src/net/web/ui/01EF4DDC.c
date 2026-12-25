/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Obj Obj;
typedef struct { char _p0[0x48]; s32 (*f48)(Obj *); } Vt;
struct Obj { char _p0[8]; Vt *vt; };
extern char D_0019C8C0[];
extern void assert_fail(const char *, s32);
extern Obj *func_01EF58C4(s32, void *);
extern void func_01EF4E64(Obj *, void *);
/* Creates a 0xA0-byte object on the given heap, constructs it and asserts that it was made and
   reports no error. */
Obj *func_01EF4DDC(void *heap) {
    Obj *object = func_01EF58C4(0xA0, heap);
    func_01EF4E64(object, heap);
    if (object == 0) {
        assert_fail(D_0019C8C0, 0x2F);
    }
    if (object->vt->f48(object)) {
        assert_fail(D_0019C8C0, 0x30);
    }
    return object;
}

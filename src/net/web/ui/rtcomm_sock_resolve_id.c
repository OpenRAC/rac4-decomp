/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Obj Obj;
typedef struct {
    char _p0[0x10];
    s32 (*f10)(Obj *, s32, s32, s32);
    s32 (*f14)(Obj *, s32, s32, s32);
    char _p18[0x24];
    s32 (*f3C)(Obj *);
} Vt;
struct Obj { char _p0[8]; Vt *vt; };
/* Calls one of two methods of the object with the same arguments, chosen by a third method's
   result. */
s32 rtcomm_sock_resolve_id(Obj *object, s32 a, s32 b, s32 c) {
    if (object->vt->f3C(object)) {
        return object->vt->f14(object, a, b, c);
    }
    return object->vt->f10(object, a, b, c);
}

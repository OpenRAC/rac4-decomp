/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Obj Obj;
typedef struct { char _p[0x1C]; s32 (*f1C)(Obj *, s32); } Vt;
struct Obj { Vt *vt; };
typedef struct { Obj *obj; s32 pad; } Ent;
/* Calls a virtual method on each of the 8 slot objects, stopping at the first that fails;
   returns the last result. */
s32 func_01F07554(Ent *slot, s32 arg) {
    s32 ok = 1;
    s32 i;
    for (i = 0; i < 8 && ok != 0; i++) {
        Obj *o = slot->obj;
        slot++;
        if (o != 0) {
            ok = o->vt->f1C(o, arg);
        }
    }
    return ok;
}

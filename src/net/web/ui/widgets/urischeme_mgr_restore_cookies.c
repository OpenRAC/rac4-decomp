/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Obj Obj;
typedef struct { char _p[0x1C]; s32 (*f1C)(Obj *, s32); } Vt;
struct Obj { Vt *vt; };
typedef struct { Obj *obj; s32 pad; } Ent;
/* Has each of the 8 connection handlers restore its cookies (slot 0x1C), stopping at the first that fails; returns
   the last result. */
s32 urischeme_mgr_restore_cookies(Ent *slot, s32 arg) {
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

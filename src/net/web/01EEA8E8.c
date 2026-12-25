/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Sub Sub;
typedef struct { char _p0[0x1C]; void (*f1C)(Sub *, s32, s32); } SubVT;
struct Sub { SubVT *vt; };
typedef struct Obj Obj;
typedef struct { char _p0[0x54]; void (*f54)(Obj *); } VT;
struct Obj { VT *vt; char _p4[0x8AB8]; Sub *f8ABC; s32 f8AC0; };
extern s32 http_connection_get_state(void *arg0);

/* Calls virtual slot 0x54, then when the state is 2 releases the attached sub-object and clears its two words. */
void func_01EEA8E8(Obj *o) {
    o->vt->f54(o);
    if (http_connection_get_state(o) == 2) {
        if (o->f8ABC != 0) {
            o->f8ABC->vt->f1C(o->f8ABC, o->f8AC0, 1);
            o->f8ABC = 0;
            o->f8AC0 = 0;
        }
    }
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Sub Sub;
typedef struct { char _p0[0x1C]; void (*on_close)(Sub *, s32, s32); } SubVT;
struct Sub { SubVT *vt; };
typedef struct Obj Obj;
typedef struct { char _p0[0x54]; void (*update)(Obj *); } HttpConnectionMethods;
struct Obj { HttpConnectionMethods *vt; char _p4[0x8AB8]; Sub *listener; s32 listener_context; };
extern s32 http_connection_get_state(void *arg0);

/* Calls virtual slot 0x54, then when the state is 2 releases the attached sub-object and clears its two words. */
void http_connection_step(Obj *o) {
    o->vt->update(o);
    if (http_connection_get_state(o) == 2) {
        if (o->listener != 0) {
            o->listener->vt->on_close(o->listener, o->listener_context, 1);
            o->listener = 0;
            o->listener_context = 0;
        }
    }
}

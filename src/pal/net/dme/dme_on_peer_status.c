/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Obj Obj;
typedef struct { Obj *obj; s32 code; s32 user_data; } Msg;
struct Obj {
    char _p0[0x450];
    s32 flags;
    char _p454[0x14];
    s32 connection_type;
};
typedef struct {
    char _p0[0x18];
    s32 (*is_active)(Obj *);
    char _p1C[0x48];
    s32 (*on_status)(Obj *, s32);
} Handler;

extern void *libc_memset(void *, s32, s32);
extern void (*dme_peer_status_callback)(Msg *);
extern s32 dme_peer_status_user;
extern Handler *dme_stream_api_pal;

/* Clears bit 0 of the object's flags and posts a message with the code, or passes the code to the handler table. */
void dme_on_peer_status(u16 code, Obj *o) {
    Msg m;
    if (o == 0) {
        return;
    }
    if (o->connection_type == 2) {
        o->flags &= ~1;
        if (dme_peer_status_callback != 0) {
            libc_memset(&m, 0, 0xC);
            m.obj = o;
            m.code = code;
            m.user_data = dme_peer_status_user;
            dme_peer_status_callback(&m);
        }
    } else if (dme_stream_api_pal != 0) {
        if (dme_stream_api_pal->is_active(o)) {
            dme_stream_api_pal->on_status(o, code);
        }
    }
}

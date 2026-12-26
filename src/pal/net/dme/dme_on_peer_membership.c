/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { s32 a; s32 b; } Pair;

typedef struct Obj {
    char _p0[0x45C];
    s32 f45C;
    char _p460[0x8];
    s32 connection_type;
    char _p46C[0x8];
    void *transport_session;
} Obj;

typedef struct Source {
    char _p0[0x18];
    Pair f18;
    s32 f20;
} Source;

typedef struct Filter Filter;
struct Filter {
    char _p0[0x8];
    s32 (*f8)(void *, s32, s32 *, Filter *);
    s32 (*fC)(void *, s32, s32, Pair *, s32 *);
};

typedef struct {
    char _p0[0x14];
    void (*on_member_left)(Obj *, s32);
    s32 (*is_active)(Obj *);
    void (*on_member_joined)(Obj *, s32, s32);
} Handler;

extern s32 dme_peer_connected(void *arg0, s32 arg1, Pair arg2, s32 arg3);
extern s32 dme_peer_disconnected(void *arg0, u32 arg1);
extern Filter *net_transport_api_pal;
extern s32 *dme_runtime;
extern Handler *dme_stream_api_pal;

/* Mode 0: in state 2, runs the two filter callbacks and on success counts the event and calls `dme_peer_connected`, then offers the code to the handler table; modes 1-2: in state 2, offers it to the handler table and calls `dme_peer_disconnected`. */
void dme_on_peer_membership(u16 code, u32 mode, Obj *o)
{
    s32 value;

    if (o == 0) {
        return;
    }
    switch (mode) {
    case 0:
        if (o->connection_type == 2) {
            value = -1;
            if (net_transport_api_pal->f8(o->transport_session, code, &value, net_transport_api_pal) != 0) {
                return;
            }
            if (net_transport_api_pal->fC(o->transport_session, code, value, &((Source *)dme_runtime)->f18, &((Source *)dme_runtime)->f20) != 0) {
                return;
            }
            o->f45C++;
            dme_peer_connected(o, code, ((Source *)dme_runtime)->f18, ((Source *)dme_runtime)->f20);
        }
        if (dme_stream_api_pal != 0 && dme_stream_api_pal->is_active(o)) {
            dme_stream_api_pal->on_member_joined(o, code, 0);
        }
        break;
    case 1:
    case 2:
        if (o->connection_type == 2) {
            if (dme_stream_api_pal != 0 && dme_stream_api_pal->is_active(o)) {
                dme_stream_api_pal->on_member_left(o, code);
            }
            dme_peer_disconnected(o, code);
        }
        break;
    }
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[0x124];
    s32 f124;
    char _p128[0x14];
    s32 f13C;
    void (*f140)(void *, s32);
    s32 f144;
} Ctx;

typedef struct { char _p0[0x10]; s32 f10; } Ctx2;
typedef struct { char _p0[0xC]; s32 fC; } Obj400;
typedef struct { char _p0[0x400]; Obj400 *f400; u32 f404; } Obj;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } Grp;

extern Ctx *net_object_context[];
extern Ctx2 *dme_runtime;

extern void dme_send_peer_description(Obj *, s32);
extern void func_01EA3B10(Obj *, s32);
extern Grp *net_client_record_get(Obj *, u32);
extern s32 net_set_host_index(void *, u32);
extern void net_stop(Obj *);
extern void net_reset_peer_record(Obj *, u32);

/* Message handler for the host's range assignment: stores the local object and record range
   starts, marks this client as a member and records the host. If the context is in mode 1 it
   stops instead and reports code 7. */
s32 net_handle_join_accept(Obj *conn, s32 arg1, u32 host_index, u16 *message) {
    void (*callback)(void *);
    Obj400 *local_state;
    Grp *peer;
    u32 s2;

    if (conn == NULL) {
        return -1;
    }
    if (host_index >= 0x100U) {
        return -1;
    }
    if (net_object_context[0]->f124 != 0) {
        return 4;
    }
    s2 = conn->f404;
    if (s2 == 0x100) {
        return -1;
    }
    peer = net_client_record_get(conn, s2);
    if (peer == NULL) {
        return -1;
    }
    if (net_object_context[0]->f13C == 1) {
        net_stop(conn);
        callback = net_object_context[0]->f140;
        if (callback != NULL) {
            s32 buf[2];
            s32 v = net_object_context[0]->f144;
            buf[0] = 7;
            buf[1] = v;
            callback(buf);
            net_object_context[0]->f140 = NULL;
            net_object_context[0]->f144 = 0;
        }
        return 4;
    }
    local_state = conn->f400;
    if (local_state == NULL) {
        return -1;
    }
    local_state->fC = 4;
    dme_send_peer_description(conn, -1);
    net_set_host_index(conn, host_index);
    net_object_context[0]->f124 = 1;
    {
        u16 a = message[0];
        u16 b = message[1];
        peer->f0 = dme_runtime->f10;
        peer->f8 = a;
        peer->f10 = b;
    }
    func_01EA3B10(conn, 1);
    net_reset_peer_record(conn, s2);
    return 4;
}

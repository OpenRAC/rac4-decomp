/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Session Session;
typedef struct { s32 id, slot, tag, type, sent, received, reserved[2], active; } Member;
typedef struct {
    Session *session;
    s32 flags, result;
    void *context;
} Change;
typedef struct {
    Session *session;
    s32 state, result, status;
    void *context;
} Completion;
typedef void (*Callback)(Completion *);
struct Session {
    u8 pad00[0x400];
    Member *member;
    s32 index, reserved;
    s32 queue[7];
    Callback complete;
    void *context;
    Callback closed;
    void *closeData;
    u8 pad38[16];
    void (*notify)(Change *);
    void *notifyData;
    u32 flags;
    s32 state, code, remaining;
    u8 pad60[8];
    s32 type, reserved2;
    void *handle, *channel;
    u8 pad78[20];
    u8 pending;
    u8 pad8D[3];
    u8 timestamp[16];
    s32 queued, active, notified;
};
typedef struct {
    u8 pad00[8];
    void (*update)(Session *);
    u8 pad0C[12];
    s32 (*enabled)(Session *);
} Service;
typedef struct {
    u8 pad00[16];
    s32 (*start)(void *, s32, Member *, s32 *);
    u8 pad14[36];
    void (*close)(void *);
} Transport;
extern Service *dme_stream_api;
extern Transport *net_transport_api;
extern void *libc_memset(void *, s32, u32);

typedef struct {
    Session *session;
    s32 reason;
    Callback closed;
    void *context;
} Request;
typedef struct {
    u8 pad00[20];
    void (*release)(void *, s32);
} Backend;
typedef struct { s32 id; u8 local[8]; s32 active; } Owner;
extern s32 dme_room_clock_running, dme_peer_transport_initialized;
extern Backend *net_session_api;
extern Owner *dme_runtime;
extern s32 net_clock_get(void *);
extern void net_id_table_destroy(s32 *);
extern void dme_close_connection(Session *);
extern void rt_address_clear(void *);

/* Close an active session and defer completion if the channel must drain. */
s32 dme_close_session(Request *request)
{
    Session *s;
    Completion event;

    if (!request)
        return 23;
    s = request->session;
    if (!s)
        return 23;
    if (s->active)
        dme_room_clock_running = 0;
    if (!request->closed)
        return 23;
    if (dme_stream_api && dme_stream_api->enabled(s))
        dme_stream_api->update(s);
    if ((u32)s->state - 1 < 4) {
        s->state = 5;
        if (dme_peer_transport_initialized && s->type == 2) {
            net_transport_api->close(s->channel);
            net_clock_get(s->timestamp);
            s->closed = request->closed;
            s->closeData = request->context;
            s->pending = 1;
        }
        if (s->type != 2) {
            net_session_api->release(s->handle, request->reason);
            s->state = 0;
            libc_memset(&event, 0, sizeof(event));
            event.session = s;
            event.state = 0;
            event.result = 0;
            event.status = 0;
            event.context = request->context;
            if (dme_peer_transport_initialized && s->channel) {
                net_transport_api->close(s->channel);
                net_clock_get(s->timestamp);
                s->closed = request->closed;
                s->closeData = request->context;
                s->pending = 1;
            } else {
                request->closed(&event);
            }
        }
    }
    if (s->queued) {
        s->queued = 0;
        s->notified = 0;
        net_id_table_destroy(s->queue);
    }
    if (!s->pending)
        dme_close_connection(s);
    rt_address_clear(dme_runtime->local);
    dme_runtime->active = 0;
    return 0;
}

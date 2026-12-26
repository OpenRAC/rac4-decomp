/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef s32 (*Callback)(s32, s32);

typedef struct {
    s32 f0;
    Callback f4;
    Callback done;
} Request;

typedef struct {
    s32 f0;
    Callback f4;
    void (*handler)(void *);
    s32 argument;
} Call;

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern Callback net_disconnect_callback[];
extern s32 net_disconnect_done;
extern void net_slot_close_all(void);
extern s32 dme_disconnect(Call *);
extern void net_run_pending_callback(void *);

/* Starts a request whose end is told to the caller's function. */
s32 net_lobby_disconnect(Request *request, s32 argument) {
    Call call;
    s32 i;

    if (request == 0) {
        return -0x15;
    }
    if (request->f0 == 0) {
        return -0x15;
    }
    if (request->done == 0) {
        return -0x15;
    }
    if (net_lobby_state != 1) {
        return -0xF;
    }
    if (net_lobby_connection == 0) {
        return -0x10;
    }
    net_disconnect_callback[0] = request->done;
    call.f0 = request->f0;
    call.f4 = request->f4;
    call.handler = net_run_pending_callback;
    call.argument = argument;
    net_slot_close_all();
    net_disconnect_done = 0;
    i = dme_disconnect(&call);
    net_lobby_connection = 0;
    return i == 0 ? 0 : -3;
}

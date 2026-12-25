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
extern Callback D_00169D44[];
extern s32 D_00169D4C;
extern void func_01ED9358(void);
extern s32 dme_disconnect(Call *);
extern void net_run_pending_callback(void *);

/* Starts a request whose end is told to the caller's function. */
s32 func_01ED5FE8(Request *request, s32 argument) {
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
    D_00169D44[0] = request->done;
    call.f0 = request->f0;
    call.f4 = request->f4;
    call.handler = net_run_pending_callback;
    call.argument = argument;
    func_01ED9358();
    D_00169D4C = 0;
    i = dme_disconnect(&call);
    net_lobby_connection = 0;
    return i == 0 ? 0 : -3;
}

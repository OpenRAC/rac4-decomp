/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char pad0[0x20]; s32 connected; } Entry;
typedef struct { Entry *clients[0x11D]; void *transport_session; } Session;
typedef struct { char pad0[0x18]; s32 f18[2]; s32 f20; } Clock;
typedef struct {
    char pad0[8];
    s32 (*f8)(void *, s32, s32 *);
    s32 (*fC)(void *, s32, s32, s32 *, s32 *);
} Api;

extern Clock *dme_runtime;
extern Api *net_transport_api;
extern s32 func_01EA55E8(void);
extern void dme_receive(s32, Session *, s32, s32, s32);

/* Looks a member up through the network interface and, when it is known, passes the call on. */
void dme_on_peer_data(u16 index, s32 arg1, s32 arg2, s32 check, Session *session) {
    s32 id = -1;

    if (net_transport_api->f8(session->transport_session, index, &id) != 0) {
        return;
    }
    if (net_transport_api->fC(session->transport_session, index, id, dme_runtime->f18, &dme_runtime->f20) != 0) {
        return;
    }
    if (check != 0) {
        if (session->clients[index] == NULL || session->clients[index]->connected == 0) {
            return;
        }
    }
    dme_receive(func_01EA55E8(), session, index, arg1, arg2);
}

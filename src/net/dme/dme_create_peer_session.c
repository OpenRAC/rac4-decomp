/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Everything the transport needs to open a session. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    void (*done_callback)(void);
    void (*on_close)();
    void (*on_status)();
    void (*on_membership)();
    void (*on_data)();
    void (*on_update)();
    void (*id_update_handler)();
    void (*id_request_handler)();
    void (*id_release_handler)();
    void (*peer_flags_handler)();
    void *user_data;
} Setup;

typedef struct {
    u8 pad0[0x474];
    s32 transport_session;
} Connection;

typedef struct {
    s32 (*open)(Setup *, s32 *);
    void (*close)(s32);
} Transport;

typedef struct {
    u8 pad0[0x3C];
    s32 network_mode;
} Config;

typedef struct {
    u8 pad0[0x90];
    s32 f90;
} Driver;

extern Config *dme_runtime;
extern Transport *net_transport_api;
extern Driver *D_00167F40;
extern void *libc_memset(void *, s32, u32);
extern void dme_on_peer_close();
extern void dme_set_peer_flags();
extern void dme_on_peer_status();
extern void dme_on_peer_membership();
extern void dme_on_peer_data();
extern void dme_on_peer_update();
extern void dme_apply_id_update();
extern void dme_submit_id_request();
extern void func_01EA6A58();

/* Opens the transport's session of a connection that has none yet, with the caller's settings and the callbacks for
 * its events. When that fails, the handle is closed and cleared again and the result is 0x25; otherwise it is 0. */
s32 dme_create_peer_session(Connection *connection, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                  s32 mode, void (*done)(void))
{
    Setup setup;
    s32 exclusive;

    if (connection->transport_session == 0) {
        switch (mode) {
        case 0:
            exclusive = 1;
            break;
        case 1:
            exclusive = 0;
            break;
        default:
            exclusive = 1;
            break;
        }
        libc_memset(&setup, 0, sizeof(setup));
        if (dme_runtime->network_mode == 2) {
            setup.f10 = D_00167F40->f90;
            setup.f1C = 1;
        }
        setup.f0 = a1;
        setup.f4 = a3;
        setup.f14 = a6;
        setup.f18 = a2;
        setup.f8 = a4;
        setup.fC = a5;
        setup.f20 = a7;
        setup.f24 = exclusive;
        setup.done_callback = done;
        setup.on_close = dme_on_peer_close;
        setup.on_status = dme_on_peer_status;
        setup.on_membership = dme_on_peer_membership;
        setup.on_data = dme_on_peer_data;
        setup.on_update = dme_on_peer_update;
        setup.peer_flags_handler = dme_set_peer_flags;
        setup.id_update_handler = dme_apply_id_update;
        setup.id_request_handler = dme_submit_id_request;
        setup.id_release_handler = func_01EA6A58;
        setup.user_data = connection;
        if (net_transport_api->open(&setup, &connection->transport_session) != 0) {
            net_transport_api->close(connection->transport_session);
            connection->transport_session = 0;
            return 0x25;
        }
    }
    return 0;
}

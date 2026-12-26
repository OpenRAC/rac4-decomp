/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct DmeConnection DmeConnection;
typedef struct { DmeConnection *obj; s32 state; s32 reason; s32 error_code; s32 user_data; } DmeDisconnectEvent;
struct DmeConnection {
    char _p0[0x430];
    void (*disconnect_callback)(DmeDisconnectEvent *);
    s32 disconnect_user_data;
    char _p438[0x1C];
    s32 link_state;
    char _p458[0x10];
    s32 connection_type;
};
extern void *libc_memset(void *, s32, s32);
/* Reports a lost peer link to the disconnect callback: state 4, reason 1, code 0xE for a timeout
   (0xD4E9) and 0x25 for anything else. Only for peer connections with a callback. */
void dme_on_peer_close(s32 status, DmeConnection *connection) {
    DmeDisconnectEvent event;
    if (connection == 0) {
        return;
    }
    if (connection->connection_type != 2) {
        return;
    }
    if (connection->disconnect_callback == 0) {
        return;
    }
    libc_memset(&event, 0, 0x14);
    event.obj = connection;
    connection->link_state = 4;
    event.state = 4;
    event.reason = 1;
    if (status == 0xD4E9) {
        event.error_code = 0xE;
    } else {
        event.error_code = 0x25;
    }
    event.user_data = connection->disconnect_user_data;
    connection->disconnect_callback(&event);
}

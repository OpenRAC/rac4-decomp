/* cflags: @ee296 -O2 -G0 */
#include "net_session.h"
#include "names/core.h"
#include "names/net.h"

/* Fills a 0x14-byte stack block, stores 4 at connection+0x454, then calls the function pointer at connection+0x430 with the block. */
extern void libc_memset(void *, s32, s32);

typedef struct NetDisconnectEvent {
    s32 connection;
    s32 state;
    s32 reason;
    s32 error_code;
    s32 user_data;
} NetDisconnectEvent;

/* Tells the connection's disconnect callback that the link closed: state 3 plus one (4) is
   stored and the event carries reason 1 and the saved user data. */
void dme_on_disconnect(u8 *connection, s32 unused_event) {
    NetDisconnectEvent event;
    void (*callback)(void *);

    if (*(s32 *)(connection + 0x430) != 0) {
        libc_memset(&event, 0, 0x14);
        event.connection = (s32)connection;
        *(s32 *)(connection + 0x454) = 4;
        event.state = 4;
        event.reason = 1;
        event.user_data = *(s32 *)(connection + 0x434);
        event.error_code = 0;
        callback = (void (*)(void *))*(s32 *)(connection + 0x430);
        callback(&event);
    }
}

/* cflags: @ee296 -O2 -G0 */
#include "net_session.h"
#include "names/core.h"
#include "names/net.h"

/* Fills a 0x14-byte stack block, stores 4 at connection+0x454, then calls the function pointer at connection+0x430 with the block. */
extern void libc_memset(void *, s32, s32);

typedef struct NetDisconnectEvent {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} NetDisconnectEvent;

/* Tells the connection's disconnect callback that the link closed: state 3 plus one (4) is
   stored and the event carries reason 1 and the saved user data. */
void dme_on_disconnect(u8 *connection, s32 unused_event) {
    NetDisconnectEvent event;
    void (*callback)(void *);

    if (*(s32 *)(connection + 0x430) != 0) {
        libc_memset(&event, 0, 0x14);
        event.f0 = (s32)connection;
        *(s32 *)(connection + 0x454) = 4;
        event.f4 = 4;
        event.f8 = 1;
        event.f10 = *(s32 *)(connection + 0x434);
        event.fC = 0;
        callback = (void (*)(void *))*(s32 *)(connection + 0x430);
        callback(&event);
    }
}

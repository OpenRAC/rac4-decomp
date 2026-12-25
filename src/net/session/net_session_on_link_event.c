/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef void (*Handler)(void **, void *, s32);

extern void func_01EBE4D8(void *, void *);
extern void net_session_on_link_incoming(void *, void *);
extern void func_01EB94B0(void *, void *);
extern void net_session_on_link_error(void *, s32, s32);
extern s32 net_session_on_link_lost_event_4(s32, s32, s32);
extern s32 net_session_on_link_lost_event_3(s32, s32, s32);
extern s32 net_session_on_link_lost_event_5(s32, s32, s32);

/* Picks the handler for the message kind and calls it on the session when it belongs to transport. */
void net_session_on_link_event(void *transport, void *link, u32 event, s32 arg3, void **session)
{
    Handler handler = NULL;

    if (*session != transport) {
        func_01EBE4D8(transport, link);
        if (*session != transport) {
            return;
        }
    }
    switch (event) {
    case 0:
        handler = (Handler)net_session_on_link_incoming;
        break;
    case 1:
        handler = (Handler)func_01EB94B0;
        break;
    case 2:
        handler = (Handler)net_session_on_link_error;
        break;
    case 4:
        handler = (Handler)net_session_on_link_lost_event_4;
        break;
    case 3:
        handler = (Handler)net_session_on_link_lost_event_3;
        break;
    case 5:
        handler = (Handler)net_session_on_link_lost_event_5;
        break;
    }
    if (handler != NULL) {
        handler(session, link, arg3);
    }
}

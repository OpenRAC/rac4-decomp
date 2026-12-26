/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_address_query_keep_alive(void *o);
extern s32 net_address_query_poll_reply(void *o);

/* Runs one step of the query according to its state: 0 is idle, 1 is waiting. */
s32 net_address_query_update(void *query) {
    s32 result = 0;
    if (query == NULL) return 2;
    switch (*(s32 *)((u8 *)query + 0x3C)) {
    case 0: result = net_address_query_keep_alive(query); break;
    case 1: result = net_address_query_poll_reply(query); break;
    }
    return result;
}

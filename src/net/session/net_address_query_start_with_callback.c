/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; } A8;
typedef struct { s32 a, b; } P8;
typedef struct { char _p0[0x3C]; s32 pending; char _p40[4]; void *callback; void *callback_context; } Obj;
extern s32 net_address_query_start(Obj *o, A8 addr, s32 a, void *b);
extern void net_address_query_forward_result(void *o, s32 a1, P8 p, s32 a3);
/* Stores the callback and its context, then starts the query with `net_address_query_forward_result` as handler. */
s32 net_address_query_start_with_callback(Obj *query, A8 addr, s32 port, void *callback, void *context) {
    if (query == 0) {
        return 2;
    }
    if (query->pending != 0) {
        return 0xD6DA;
    }
    query->callback = callback;
    query->callback_context = context;
    return net_address_query_start(query, addr, port, net_address_query_forward_result);
}

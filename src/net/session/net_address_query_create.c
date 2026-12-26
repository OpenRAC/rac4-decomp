/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"

typedef struct { s32 socket; s32 local_address; char _p8[0xC]; s32 f14; } Obj;
extern s32 dme_heap_calloc(Obj **, s32);
extern void dme_heap_free(Obj **);
/* Allocates a 0x4C-byte query object for a socket, records the local address in it and returns
   it through the first argument. */
s32 net_address_query_create(Obj **out, s32 socket, s32 user_value) {
    Obj *query = 0;
    s32 result;
    if (out == 0) {
        return 2;
    }
    *out = 0;
    if (socket == 0) {
        return 2;
    }
    if (dme_heap_calloc(&query, 0x4C) != 0) {
        return 100;
    }
    result = rt_get_local_address(&query->local_address);
    if (result != 0) {
        dme_heap_free(&query);
        return result;
    }
    query->f14 = user_value;
    query->socket = socket;
    *out = query;
    return result;
}

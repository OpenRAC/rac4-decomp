/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 lo; s32 hi; } Pair;

extern s32 rt_socket_query_endpoint(s32, s32 *, Pair, s32);
extern s32 rt_address_discovery[];

/* Clear the output before querying the active context. */
s32 rt_discovery_query(s32 *matched, Pair address, s32 port)
{
    *matched = 0;
    if (rt_address_discovery[0]) {
        return rt_socket_query_endpoint(rt_address_discovery[1], matched, address, port);
    }
    return 5;
}

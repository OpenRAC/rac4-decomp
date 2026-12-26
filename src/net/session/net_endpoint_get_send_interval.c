/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char pad[0x70]; s32 send_interval; } NetEndpoint;
// Clears the output and copies the context value when available.
s32 net_endpoint_get_send_interval(NetEndpoint *arg0, s32 *arg1) {
    s32 result = 0xD2F2;
    *arg1 = 0;
    if (arg0 == NULL) return result;
    {
        s32 value = arg0->send_interval;
        result = 0;
        *arg1 = value;
    }
    return result;
}

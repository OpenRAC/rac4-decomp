/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char pad[0x404]; s32 client_index; } DmeConnection;
// Sets the output default and copies the context value if available.
s32 dme_get_client_index(s32 *out, DmeConnection *ctx) {
    s32 result = 0x17;
    if (out == NULL) return result;
    *out = 0x100;
    if (ctx == NULL) return result;
    { s32 value = ctx->client_index; result = 0; *out = value; }
    return result;
}

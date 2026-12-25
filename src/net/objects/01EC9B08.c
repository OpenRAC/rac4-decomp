/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

// Sets the output default and copies the context value if available.
s32 func_01EC9B08(s32 *out, NetGroupIndexContext *ctx) {
    s32 result = 0x17;
    if (out == NULL) return result;
    *out = 0x100;
    if (ctx == NULL) return result;
    { s32 value = ctx->f408; result = 0; *out = value; }
    return result;
}

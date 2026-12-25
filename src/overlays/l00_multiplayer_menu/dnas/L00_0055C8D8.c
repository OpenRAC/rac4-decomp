/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern s32 func_00127A08(s32);
extern s32 sce_sif_call_rpc(void *, s32, s32, s32, s32, void *, s32, s32, s32);

/* call the RPC, retrying up to 100 times with a 10 ms delay between tries */
/* Issue the RPC command with the supplied mode, buffers and completion callback.
 * Retry up to 100 times and return zero or -1. */
s32 func_L00_0055C8D8(void *client, s32 command, s32 mode, s32 request, s32 request_size, void *reply, s32 reply_size, s32 callback, s32 argument) {
    s32 attempt;
    s32 ret;

    attempt = 0;
    for (;;) {
        attempt++;
        if (attempt > 100) {
            ret = -1;
            break;
        }
        if (sce_sif_call_rpc(client, command, mode, request, request_size, reply, reply_size, callback, argument) == 0) {
            ret = 0;
            break;
        }
        if (func_00127A08(10000) < 0) {
            ret = -1;
            break;
        }
    }
    return ret;
}

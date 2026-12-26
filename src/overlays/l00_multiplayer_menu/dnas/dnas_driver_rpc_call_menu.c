/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D5288 (src/levels/39_multiplayer_menu/L39_004D4700.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 sce_sif_call_rpc(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 kernel_delay_thread(s32);

/* Issue the RPC command with the supplied mode, buffers and completion callback.
 * Retry up to 100 times and return zero or -1. */
s32 dnas_driver_rpc_call_menu(void *client, s32 command, s32 mode, s32 request, s32 request_size, void *reply, s32 reply_size, s32 callback, s32 argument) {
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
        if (kernel_delay_thread(10000) < 0) {
            ret = -1;
            break;
        }
    }
    return ret;
}

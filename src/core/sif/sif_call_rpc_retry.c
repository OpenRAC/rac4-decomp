/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);
extern s32 kernel_delay_thread(s32 microseconds);

/* Calls an IOP RPC function, retrying with a growing delay (up to 101 tries) while the call
   fails, unless failFast is set. Returns 1 if it still failed. */
s32 sif_call_rpc_retry(void *client, s32 command, u32 mode, const void *send, s32 sendSize, void *receive, s32 receiveSize, void (*complete)(void *), void *argument, s32 fail_fast)
{
    s32 failed = 0;
    s32 delay = 1;
    s32 attempt = 0;

    do {
        failed = (u32)sce_sif_call_rpc(client, command, mode, send, sendSize,
                                    receive, receiveSize, complete, argument) >>
                 31;
        if (!failed || fail_fast) {
            break;
        }
        kernel_delay_thread(delay * 1000);
        if (delay < 127) {
            delay *= 2;
        }
        attempt++;
    } while (attempt < 101);
    return failed;
}

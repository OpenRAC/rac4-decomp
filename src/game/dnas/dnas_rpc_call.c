/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 kernel_delay_thread(s32);
extern s32 sce_sif_call_rpc();

/* retries `sce_sif_call_rpc` up to 100 times, waiting between failures */
s32 dnas_rpc_call(s32 client, s32 command, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 sp0)
{
    s32 i = 0;
    s32 result;

    while (1) {
        i++;
        if (i > 100) {
            result = -1;
            break;
        }
        if (sce_sif_call_rpc(client, command, a2, a3, t0, t1, t2, t3, sp0) == 0) {
            result = 0;
            break;
        }
        if (kernel_delay_thread(10000) < 0) {
            result = -1;
            break;
        }
    }
    return result;
}

/* cflags: @ee296 @eeas -O2 -G0 */
/* Separate Level 00 copy of `dnas_driver_rpc_call_mp`, adapted from OpenRAC/rac3-decomp func_L39_004D5288. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 sce_sif_call_rpc(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 kernel_delay_thread(s32);

s32 dnas_driver_rpc_call_menu(void *cd, s32 fno, s32 mode, s32 send, s32 ssize, void *recv, s32 rsize, s32 end, s32 arg) {
    s32 i;
    s32 ret;

    i = 0;
    for (;;) {
        i++;
        if (i > 100) {
            ret = -1;
            break;
        }
        if (sce_sif_call_rpc(cd, fno, mode, send, ssize, recv, rsize, end, arg) == 0) {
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

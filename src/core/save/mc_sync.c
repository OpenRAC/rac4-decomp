/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
/* Ported from rac3-decomp's func_0012E2E0 (src/boot_elf/core/12E050.c, GPL-3.0), the same code in both games. */

extern int mc_sync();
extern s32 poll_sema(s32);
extern s32 signal_sema(s32);
extern int signal_sema();
extern int poll_sema();
extern int mc_semaphore;
extern int mc_done_semaphore;
extern u8 mc_rpc_reply_buffer[];
extern s32 mc_semaphore;
extern s32 mc_current_command[];
extern s32 mc_current_command[];
extern s32 mc_semaphore;
extern u8 mc_rpc_reply_buffer[];
extern u8 mc_rpc_reply_buffer[];
extern s32 mc_semaphore;
extern u8 mc_rpc_reply_buffer[];
extern s32 mc_semaphore;
extern s32 mc_current_command[];
extern void wait_sema(s32);
extern s32 mc_done_semaphore;
/* Checks the pending memory card request, waiting for it when `mode` is 0. Returns -1 if none is
   pending, 1 once it has finished (storing its command and result) and 0 while it is still
   running. */
s32 mc_sync(s32 mode, s32 *command_out, s32 *result_out) {
    s32 busy;
    if (mc_current_command[0] == 0) {
        return -1;
    }
    busy = 0;
    if (poll_sema(mc_done_semaphore) < 0) {
        busy = 1;
    }
    if (mode == 0 && busy) {
        wait_sema(mc_done_semaphore);
        busy = 0;
    }
    busy = !busy;
    if (command_out != 0) {
        *command_out = mc_current_command[0];
    }
    if (busy != 0) {
        mc_current_command[0] = 0;
        if (result_out != 0) {
            *result_out = *(s32 *)mc_rpc_reply_buffer;
        }
        signal_sema(mc_semaphore);
    }
    return busy;
}

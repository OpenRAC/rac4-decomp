/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012E3A8 (NTSC-U func_0012E3A8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 interrupt_signal_sema();
extern s32 *mc_get_info_type_out;
extern s32 *mc_get_info_free_out;
extern s32 *mc_get_info_format_out;
extern s32 mc_done_semaphore;
/* Completion callback of a get-info request: stores the card type, free space and format state
   through the caller's pointers, then signals the semaphore. */
void mc_get_info_complete(u32 result_address) {
    s32 *result = (s32 *)(result_address | 0x20000000);
    if (mc_get_info_type_out) *mc_get_info_type_out = result[0];
    if (mc_get_info_free_out) *mc_get_info_free_out = result[1];
    if (mc_get_info_format_out) *mc_get_info_format_out = result[0x24];
    interrupt_signal_sema(mc_done_semaphore);
}

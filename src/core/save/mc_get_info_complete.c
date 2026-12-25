/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012E3A8 (NTSC-U func_0012E3A8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 func_00126BD0();
extern s32 *D_001AD8A8;
extern s32 *D_001AD8AC;
extern s32 *D_001AD8B0;
extern s32 mc_done_semaphore;
/* Completion callback of a get-info request: stores the card type, free space and format state
   through the caller's pointers, then signals the semaphore. */
void mc_get_info_complete(u32 result_address) {
    s32 *result = (s32 *)(result_address | 0x20000000);
    if (D_001AD8A8) *D_001AD8A8 = result[0];
    if (D_001AD8AC) *D_001AD8AC = result[1];
    if (D_001AD8B0) *D_001AD8B0 = result[0x24];
    func_00126BD0(mc_done_semaphore);
}

/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 func_00126BD0();
extern s32 mc_done_semaphore;

/* Card RPC completion callback: signals the done semaphore. */
void mc_rpc_end_callback(void) {
    func_00126BD0(mc_done_semaphore);
}

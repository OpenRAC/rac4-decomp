/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 ring_rpc_initialized;
extern s32 sif_set_sreg(s32, s32);
/* Clear state and dispatch mode one. */
void ring_rpc_on_iop_reset(s32 a)
{
 if (a == 1) { ring_rpc_initialized = 0; sif_set_sreg(1, 0); }
}

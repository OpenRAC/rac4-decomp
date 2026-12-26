/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 ring_rpc_initialized;
extern void sif_remove_cmd_handler(s32);
extern void system_event_remove_handler(s32);
/* Clears the flag at `ring_rpc_initialized`, removes SIF command handler 0x80000018 and calls `system_event_remove_handler`
   with 0x80000014. */
void ring_rpc_shutdown(void) {
    ring_rpc_initialized = 0;
    sif_remove_cmd_handler(0x80000018);
    system_event_remove_handler(0x80000014);
}

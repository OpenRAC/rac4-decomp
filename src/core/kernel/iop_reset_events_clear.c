/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 iop_user_reset_event_slots[];
extern s32 iop_user_reset_event_count[];
extern char iop_system_reset_event_slots_short[];
extern void *libc_memset(void *, s32, u32);
/* Clear state and initialize the buffer. */
void iop_reset_events_clear(void)
{
 iop_user_reset_event_slots[0] = 0; iop_user_reset_event_count[0] = 0; libc_memset(iop_system_reset_event_slots_short, 0, 0x200);
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 usb_input_state[];
/* Syscall ABI reference: ps2dev/ps2sdk (Academic Free License 2.0),
 * ee/kernel/include/kernel.h and syscallnr.h. Implementation reconstructed
 * from RAC4 retail; see THIRD_PARTY_NOTICES.md. */
extern s32 interrupt_signal_sema(s32);
/* Dispatch the stored value when its guard is clear. */
void usb_input_rpc_end(void)
{
    if (!usb_input_state[14]) interrupt_signal_sema(usb_input_state[10]);
}

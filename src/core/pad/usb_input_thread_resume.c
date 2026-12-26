/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 usb_input_state_full[];
extern s32 resume_thread(s32);
/* Calls `resume_thread` on the input library's thread id and returns 0 when it returns that id,
   otherwise 0x80000000 (also when there is no thread). */
u32 usb_input_thread_resume(void) {
    u8 *state = usb_input_state_full;
    if (*(s32 *)(state + 0x30) == 0) {
        return 0x80000000;
    }
    if (resume_thread(*(s32 *)(state + 0x30)) == *(s32 *)(state + 0x30)) {
        return 0;
    }
    return 0x80000000;
}

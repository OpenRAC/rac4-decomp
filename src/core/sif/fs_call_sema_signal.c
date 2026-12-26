/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 fs_call_sema;
extern void signal_sema(s32);

/* from rac2-decomp's func_0011DDC8 */
void fs_call_sema_signal(void) {
    signal_sema(fs_call_sema);
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dnas_timeout_sema_id;
extern s32 dnas_timeout_alarm_id;
extern void interrupt_signal_sema(s32);

/* Signal the timeout thread from the alarm callback and mark the timer idle.
 * Return zero. */
s32 dnas_timeout_alarm(void) {
    interrupt_signal_sema(dnas_timeout_sema_id);
    dnas_timeout_alarm_id = -1;
    return 0;
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 interrupt_signal_sema(s32 id);
extern s32 dnas_timeout_sema_id[];
extern s32 dnas_timeout_alarm_id[];

s32 dnas_timeout_alarm(void)
{
    interrupt_signal_sema(dnas_timeout_sema_id[0]);
    dnas_timeout_alarm_id[0] = -1;
    return 0;
}

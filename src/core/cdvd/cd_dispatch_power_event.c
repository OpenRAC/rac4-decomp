/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void (*cdvd_power_handler)(s32);
extern void *cdvd_power_handler_gp;
extern s32 cdvd_power_handler_argument;
extern s32 cdvd_power_handler_blocked;

/* cd_dispatch_power_event: Invoke the power handler with its argument and saved global
 * pointer unless registration is in progress. */
void cd_dispatch_power_event(void) {
    void (*handler)(s32) = cdvd_power_handler;

    if (handler != 0 && cdvd_power_handler_blocked == 0) {
        void *savedGp = CpuLoadGp(&cdvd_power_handler_gp);
        handler(cdvd_power_handler_argument);
        CpuSetGp(savedGp);
    }
}

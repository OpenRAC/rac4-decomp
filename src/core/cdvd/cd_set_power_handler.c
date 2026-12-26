/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 cdvd_poweroff_handler_state;
extern void *cdvd_power_handler;
extern void *cdvd_power_handler_gp;
extern s32 cdvd_power_handler_argument;
extern s32 cd_install_poweroff_handler(void);
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);

/* cd_set_power_handler: Register handler and argument for console power events and return the
 * previous handler. Install the SIF event hook on first use. */
void *cd_set_power_handler(void *handler, s32 argument) {
    void *previous;
    s32 restoreInterrupts;

    if (cdvd_poweroff_handler_state < 0)
        cd_install_poweroff_handler();
    restoreInterrupts = disable_interrupts();
    previous = cdvd_power_handler;
    cdvd_power_handler_argument = argument;
    cdvd_power_handler = handler;
    CpuStoreGp(&cdvd_power_handler_gp);
    if (restoreInterrupts)
        enable_interrupts();
    return previous;
}

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012AE20 (NTSC-U func_0012AE20, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 cdvd_power_handler_blocked[];
extern s32 cdvd_poweroff_handler_state[];
extern void cd_dispatch_power_event(void);
extern void sif_register_handler();
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);

/* Registers the disc power-off handler for SIF command 0x80000012. Returns 1. */
s32 cd_install_poweroff_handler(void) {
    s32 interrupts_were_on;
    cdvd_power_handler_blocked[0] = 1;
    interrupts_were_on = disable_interrupts();
    sif_register_handler(0x80000012, cd_dispatch_power_event, 0);
    if (interrupts_were_on != 0) {
        enable_interrupts();
    }
    cdvd_power_handler_blocked[0] = 0;
    cdvd_poweroff_handler_state[0] = 1;
    return 1;
}

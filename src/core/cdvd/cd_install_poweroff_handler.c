/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012AE20 (NTSC-U func_0012AE20, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 D_00165FE4[];
extern s32 D_00166008[];
extern void func_00137178(void);
extern void func_00129918();
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);

/* Registers the disc power-off handler for SIF command 0x80000012. Returns 1. */
s32 cd_install_poweroff_handler(void) {
    s32 interrupts_were_on;
    D_00165FE4[0] = 1;
    interrupts_were_on = disable_interrupts();
    func_00129918(0x80000012, func_00137178, 0);
    if (interrupts_were_on != 0) {
        enable_interrupts();
    }
    D_00165FE4[0] = 0;
    D_00166008[0] = 1;
    return 1;
}

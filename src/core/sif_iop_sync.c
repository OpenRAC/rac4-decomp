#include "common.h"
#include "names/core.h"

extern s32 sif_get_reg(s32);
extern void tty_reset_initialized(void);
extern void iop_notify_reset_events(s32, s32);

/* Returns 1 when `sif_get_reg`(4) reports flag 0x40000, else 0; that path also
   calls `tty_reset_initialized`() and sets two state flags via `iop_notify_reset_events`(1,1)/(0,1). */
s32 sif_iop_sync(void) {
    if (sif_get_reg(4) & 0x40000) {
        tty_reset_initialized();
        iop_notify_reset_events(1, 1);
        iop_notify_reset_events(0, 1);
        return 1;
    }
    return 0;
}

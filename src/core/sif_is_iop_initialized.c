#include "common.h"
#include "names/core.h"

extern s32 sif_get_reg(s32 arg0);

/* Reports whether flag 0x10000 is set for device 4. */
s32 sif_is_iop_initialized(void) {
    if (sif_get_reg(4) & 0x10000) {
        return 1;
    } else {
        return 0;
    }
}

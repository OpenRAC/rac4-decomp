/* cflags: -G0 */
#include "common.h"

extern u8 D_00173A51;

/* Sets the flag byte at D_00173A51 and returns 0. */
s32 func_001612F8(void) {
    D_00173A51 = 1;
    return 0;
}

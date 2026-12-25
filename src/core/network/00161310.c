/* cflags: -G0 */
#include "common.h"

extern u8 D_00173A51;

/* Clears the flag byte at D_00173A51 and returns 0. */
s32 func_00161310(void) {
    D_00173A51 = 0;
    return 0;
}

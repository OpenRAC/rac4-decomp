/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern u8 D_00173A51;

/* Sets the flag byte at D_00173A51 and returns 0. */
s32 net_lobby_set_connected(void) {
    D_00173A51 = 1;
    return 0;
}

/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern u8 D_00173A51;

/* Clears the flag byte at D_00173A51 and returns 0. */
s32 net_lobby_clear_connected(void) {
    D_00173A51 = 0;
    return 0;
}

/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern u8 D_00173A51;

/* Returns the flag byte at D_00173A51. */
u8 net_lobby_is_connected(void) {
    return D_00173A51;
}

/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 online_session_state[];

/* Clears the three words at +0x2BC, +0x2C0 and +0x2C4 of the network state. */
void net_clear_connection_status(void) {
    u8 *g = online_session_state;

    *(s32 *)(g + 0x2C4) = 0;
    *(s32 *)(g + 0x2BC) = 0;
    *(s32 *)(g + 0x2C0) = 0;
}

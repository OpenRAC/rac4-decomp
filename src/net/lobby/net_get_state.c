/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;

/* Returns the network library state; requests are only sent while it is 1. */
s32 net_get_state(void) {
    return net_lobby_state;
}

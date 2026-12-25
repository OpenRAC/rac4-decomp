/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_connection;

/* Returns the id of the current server connection, 0 when there is none. */
s32 net_get_connection(void) {
    return net_lobby_connection;
}

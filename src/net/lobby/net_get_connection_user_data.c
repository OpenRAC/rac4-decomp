/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_connection_user_data;

/* Returns the user data of the connection callback. */
s32 net_get_connection_user_data(void) {
    return net_connection_user_data;
}

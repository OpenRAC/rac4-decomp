/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_connection_callback;
extern s32 net_connection_user_data;

/* Clears the connection callback and its user data. */
void net_clear_connection_callback(void) {
    net_connection_callback = 0;
    net_connection_user_data = 0;
}

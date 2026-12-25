/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_connection_callback[];
extern s32 net_connection_user_data[];

/* Stores the connection callback and its user data. */
void net_set_connection_callback(s32 callback, s32 user_data) {
    net_connection_callback[0] = callback;
    net_connection_user_data[0] = user_data;
}

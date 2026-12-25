/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

/* Stores user_data in the connection's user word at +0x70, which is passed to its receive callback. */
void net_connection_set_user_data(s32 *connection, s32 user_data) {
    if (connection != 0) {
        *(s32*)((u8*)connection + 0x70) = user_data;
    }
}

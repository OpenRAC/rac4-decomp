/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_connection;
extern s32 dme_send_message(s32, s32, s32, s32, s32, s32, s32);

/* Sends size bytes of data as a message of the given class and type over the current server
   connection, through `dme_send_message`. */
s32 net_send_message(s32 msg_class, s32 msg_type, s32 size, s32 data)
{
    return dme_send_message(0x40, net_lobby_connection, 0xFFFF, msg_class, msg_type, size, data);
}

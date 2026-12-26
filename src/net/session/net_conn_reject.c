/* cflags: @ee296 -O2 -G0 */
#include "net_reply.h"
#include "names/net.h"

/* Transition a message from state 8 to state 5 before sending its reply. */
s32 net_conn_reject(s32 *writer, s32 *message)
{
    if (writer == NULL) {
        return 2;
    }
    if (message == NULL) {
        return 0xD2F3;
    }
    if (*message != 8) {
        return 0xD2F4;
    }
    *message = 5;
    net_conn_send_reset(writer, (char *)message);
    return 0;
}

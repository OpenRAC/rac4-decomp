/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

void func_01EC7920(s32, s32, s32, s32);

/* Sends the received message back on the link with the same type. */
s32 net_link_echo_message(s32 link, s32 message_type, s32 data, s32 size)
{
    func_01EC7920(link, data, size, message_type);
    return 0;
}

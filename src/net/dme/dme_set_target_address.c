/* cflags: @ee296 -O2 -G0 */
#include "net_address.h"
#include "names/net.h"

/* Parses the address text into the connection's special send address. Returns 0, or 0x17 when
   either argument is null. */
s32 dme_set_target_address(u8 *connection, const void *text) {
    s32 result = 0x17;
    if (text != 0 && connection != 0) {
        rt_address_parse(connection + 0x410, text);
        result = 0;
    }
    return result;
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

s32 dme_room_milliseconds(s32);
/* Writes the synchronized room time of a connection to out. Returns 0, or 0x17 for a null
   argument. */
s32 dme_get_time(s32 connection, s32 *out) {
    if (out == 0) {
        return 0x17;
    }
    if (connection == 0) {
        return 0x17;
    }
    *out = dme_room_milliseconds(connection);
    return 0;
}

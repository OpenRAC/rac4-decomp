/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern void ssl_write_record(s32, s32, void *, s32);

/* Sends a two-byte alert record with the given level and description. */
void ssl_send_alert(s32 link, s32 level, s32 description) {
    s8 buf[2];

    buf[0] = level;
    buf[1] = description;
    ssl_write_record(link, 0x15, buf, 2);
}

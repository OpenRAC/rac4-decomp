/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern char str_ssllib_c[];
extern char str_n_msg_size_2[];
void libc_assert_fail(char *, s32, char *);
s32 ssl_send_alert(s32, s32, s32);

/* Handles a received alert: replies with a close alert when the description is 0 and marks the
   link closing. Returns the length. */
s32 ssl_read_alert(s32 *link, void *payload, s32 length)
{
    if (length != 2)
        libc_assert_fail(str_ssllib_c, 0x573, str_n_msg_size_2);
    if (*(u8 *)((u8 *)payload + 1) == 0) {
        ssl_send_alert((s32)link, 1, 0);
        *link = 0x31;
    } else {
        *link = 0x31;
    }
    return length;
}

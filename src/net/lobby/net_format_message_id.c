/* cflags: @ee296 -O2 -G0 */
#include "net_request.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_message_id_counter;

/* Passes the request and a running id (which wraps to 0 after 999) to `net_format_id_string`, after
   clearing the string ends at +0x10 and +0x14 of the two buffers. Returns 0. */
s32 net_format_message_id(s8 *a, s32 a1, RequestHeader *b) {
    a[0x10] = 0;
    b->text[0x14] = 0;
    net_format_id_string((char *)a, net_message_id_counter, a1, b->text);
    if (net_message_id_counter >= 999) {
        net_message_id_counter = 0;
    } else {
        net_message_id_counter++;
    }
    return 0;
}

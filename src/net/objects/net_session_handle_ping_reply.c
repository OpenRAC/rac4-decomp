/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_read_le32(u8 *arg0, u32 *arg1);
extern s32 net_session_get_clock_ms(u32 *out);
extern s32 net_server_time_sample(u32 a0, s32 a1);

/* Reads a send time and a second word from the message and passes the elapsed time and that word
   to `net_server_time_sample`; probably a ping reply. */
s32 net_session_handle_ping_reply(s32 arg0, s32 arg1, u8 *data) {
    u32 sent_time;
    u32 current_time;
    u32 value;
    u32 round_trip;
    u8 *p;

    dme_read_le32(data, &sent_time);
    p = data + 4;
    net_session_get_clock_ms(&current_time);
    round_trip = current_time - sent_time;
    dme_read_le32(p, &value);
    net_server_time_sample(round_trip, value);
    return 0;
}

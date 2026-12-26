/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/pal/net.h"

extern s32 dme_write_le16(u8 *out, s32 value);
extern s32 dme_write_le32(u8 *out, u32 value);
extern s32 dme_read_le32(u8 *input, u32 *out);
extern s32 net_server_clock_advance(u32 *out);
extern s32 net_session_get_clock_ms(u32 *out);
extern void net_server_time_set(s32 value);
extern s32 net_server_time_sample(u32 delta, s32 value);

/* Updates the clock from the active peer or answers another peer's clock request. */
s32 net_session_on_clock_message(PalNetPeerState *session, u16 sender, u8 *message)
{
    u8 response[10];
    PalNetSpans spans;
    u32 timestamp;
    u32 local;
    u8 *second_field;
    s32 result;

    if (session == NULL) {
        return 2;
    }

    dme_read_le32(message + 2, &timestamp);
    if (sender == session->f1A2) {
        u32 first = timestamp;
        u32 diff;
        u32 value;

        net_session_get_clock_ms(&local);
        diff = local - first;
        dme_read_le32(message + 6, &timestamp);
        value = timestamp;
        if (session->f1E8 == 0) {
            session->f1E8 = 1;
            net_server_time_set(value);
        } else {
            net_server_time_sample(diff, value);
        }
    } else {
        dme_write_le32(response + 2, timestamp);
        second_field = response + 6;
        net_server_clock_advance(&timestamp);
        dme_write_le32(second_field, timestamp);
        dme_write_le16(response, net_make_message_header(15, sizeof(response)));
        spans.count = 0;
        spans.total = 0;
        spans.v[spans.count].data = response;
        spans.v[spans.count].size = sizeof(response);
        spans.total += sizeof(response);
        spans.count++;
        result = net_session_send_to_peer(session, &session->peers[sender], 0xF000, &spans);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

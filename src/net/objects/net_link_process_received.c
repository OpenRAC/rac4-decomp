/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 message_type; u8 f1; u16 length; s32 _p4[3]; } Hdr;
extern s32 dme_ring_consume(void *arg0, s32 arg1);
extern s32 dme_ring_repack(s32 arg0, s32 arg1, s32 arg2);
extern s32 dme_ring_read_span(void *arg0, s32 *arg1);
extern s32 dme_ring_read_pointer(void *arg0, s32 *arg1);
extern s32 dme_ring_is_wrapped(u32 *arg0, s32 *arg1);
extern s32 dme_read_le16(u8 *arg0, u16 *arg1);
extern s32 net_session_handle_message(void *, void *, u8, u8 *, u16);
extern s32 net_link_scratch_buffer[];

/* Takes whole records (type byte, 16-bit length, optional 32-bit tag) off the link's receive
   queue and handles each one, stopping when the session state changes. */
s32 net_link_process_received(s32 *session, u8 *link) {
    Hdr h;
    s32 sp10;
    u32 available;
    u8 *cursor;
    s32 r;
    s32 read_result;
    s32 handle_result;
    s32 consume_result;
    u32 record_size;
    s32 start_state;
    s32 mask;
    u8 *recv_queue;

    available = 0;
    cursor = 0;
    if (session[0] != *(s32 *)(link + 8)) {
        return 2;
    }
    recv_queue = link + 0x54;
    dme_ring_is_wrapped((u32 *)recv_queue, &sp10);
    if (sp10 != 0) {
        r = dme_ring_repack((s32)recv_queue, 1, net_link_scratch_buffer[0]);
        if (r != 0) {
            return r;
        }
    }
    dme_ring_read_span(recv_queue, (s32 *)&available);
    if (available < 3) {
        return 0;
    }
    start_state = session[2];
    mask = -0x80;
    do {
        read_result = dme_ring_read_pointer(recv_queue, (s32 *)&cursor);
        if (read_result != 0) {
            return read_result;
        }
        h.message_type = *cursor;
        dme_read_le16(cursor + 1, &h.length);
        record_size = h.length + 3;
        if (h.length != 0) {
            if (h.message_type & mask) {
                record_size = h.length + 7;
            }
        }
        if (available < record_size) {
            goto zero;
        }
        cursor = cursor + 3;
        handle_result = net_session_handle_message(session, link, h.message_type, cursor, h.length);
        if (handle_result != 0) {
            return handle_result;
        }
        consume_result = dme_ring_consume(recv_queue, (s32)record_size);
        if (consume_result != 0) {
            return consume_result;
        }
        dme_ring_read_span(recv_queue, (s32 *)&available);
        if (available < 3) {
            return 0;
        }
    } while (start_state == session[2]);
zero:
    return 0;
}

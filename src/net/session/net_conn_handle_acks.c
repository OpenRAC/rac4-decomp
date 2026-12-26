/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_read_le16(void *, u16 *);
extern s32 net_queue_free_packet(void *, void *);
extern u16 net_packet_get_sequence(u8 *a0);
extern s32 net_conn_update_round_trip(void *, void *);

/* Reads a 16-bit count and that many sequence numbers, removes each matching entry from the
   connection's send queue and updates the connection state; this is probably acknowledgement
   handling. Returns the number of bytes read through the last argument. */
s32 net_conn_handle_acks(void *connection, u8 *data, u32 size, u16 *consumed) {
    u16 count;
    u16 sequence;
    u32 i;
    s32 result;
    s32 *entry;
    u8 *header;
    s32 key;
    s32 r;

    result = 0;
    if (connection == NULL) {
        return 0xD2F3;
    }
    dme_read_le16(data, &count);
    data += 2;
    *consumed = count * 2 + 2;
    if (size < (u16)(count * 2 + 2)) {
        return 0xD2F5;
    }
    i = 0;
    if (count != 0) {
        do {
            entry = NULL;
            dme_read_le16(data, &sequence);
            data += 2;
            if ((s32)connection != -0x14) {
                entry = *(s32 **)((u8 *)connection + 0x20);
            }
            while (entry != NULL) {
                if (entry[0] != 0 && (key = entry ? (s32)entry + 0x18 : 0x10, header = entry ? (u8 *)entry + 8 : NULL, key != 0) && net_packet_get_sequence((u8 *)key) == sequence) {
                    if (*header == 2) {
                        result = net_conn_update_round_trip(connection, header + 4);
                    }
                    r = net_queue_free_packet((u8 *)connection + 0x14, entry);
                    if (r != 0) {
                        result = r;
                    }
                    if ((*(u32 *)(header + 0xC) & 0x8800) == 0x8800 && (u32)(*(s32 *)connection - 9) < 2U) {
                        *(s32 *)connection = 0xC;
                    } else if (*(u16 *)(header + 0xC) & 0x2000) {
                        *(s32 *)connection = 5;
                    }
                    entry = NULL;
                } else {
                    entry = (s32 *)entry[1];
                }
            }
            i++;
        } while (i < count);
    }
    return result;
}

/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 session_id;
    u8 pad4[0xA0 - 4];
    s32 user_data;
    u8 padA4[0xB8 - 0xA4];
    void (*data_callback)(s32, s32, s32, u8 *, u32, u16, u8 *, u16, s32);
} NetSession;

extern void *libc_memcpy(void *, const void *, u32);
extern s32 dme_read_u8(u8 *, u8 *);
extern s32 dme_read_le16(u8 *, u16 *);
extern s32 dme_read_le32(u8 *, u32 *);
extern void net_server_time_set(s32);
extern s32 net_session_is_index_valid(u32);

/* Reads the optional parts of a connection message, one per flag of its first byte: seven bytes that are skipped, the
 * other side's clock, one word or three halves for each peer of a set, and data for the callback. */
s32 net_session_handle_sync_update(NetSession *connection, s32 unused, u8 *p, u32 size) {
    u16 number = 0;
    u16 first;
    u16 second;
    u16 third;
    u8 peers[0x80];
    u16 count;
    u8 targets[0x80];
    u8 data[0x7F0];
    u8 skipped;
    u32 clock;
    u32 word;
    s32 known = 0;
    s32 numbered = 0;
    u32 length = 0;
    u8 flags;
    u32 i;
    u32 j;
    u32 handle;
    u16 total;
    u8 mask;

    flags = *p++;
    if (flags & 2) {
        dme_read_u8(p++, &skipped);
        dme_read_u8(p++, &skipped);
        dme_read_u8(p++, &skipped);
        dme_read_u8(p++, &skipped);
        dme_read_u8(p++, &skipped);
        dme_read_u8(p++, &skipped);
        dme_read_u8(p++, &skipped);
    }
    if (flags & 4) {
        dme_read_le32(p, &clock);
        p += 4;
        net_server_time_set(clock);
    }
    if (flags & 8) {
        known = 1;
        length = *p++;
        if (length & 0x80) {
            numbered = 1;
        } else {
            numbered = 0;
        }
        length &= 0x7F;
        if (length == 0) {
            return 2;
        }
        number = 0;
        if (numbered) {
            dme_read_le16(p, &number);
            p += 2;
        }
        libc_memcpy(peers, p, length);
        p += length;
        for (i = 0; i < length; i++) {
            for (j = 0; j < 8; j++) {
                mask = 1 << j;

                if (mask & peers[i]) {
                    dme_read_le32(p, &word);
                    p += 4;
                }
            }
        }
    }
    if (flags & 0x10) {
        if (!known) {
            /* FAKEMATCH: nothing reads this store; CSE takes its register for `numbered = 1`, as on the disc. */
            known = 1;
            length = *p++;
            if (length & 0x80) {
                numbered = 1;
            }
            length &= 0x7F;
            if (length == 0) {
                return 2;
            }
            number = 0;
            if (numbered) {
                dme_read_le16(p, &number);
                p += 2;
            }
            libc_memcpy(peers, p, length);
            p += length;
        }
        for (i = 0; i < length; i++) {
            for (j = 0; j < 8; j++) {
                mask = 1 << j;

                if (mask & peers[i]) {
                    dme_read_le16(p, &first);
                    p += 2;
                    dme_read_le16(p, &second);
                    p += 2;
                    dme_read_le16(p, &third);
                    p += 2;
                }
            }
        }
    }
    if (flags & 0x20) {
        numbered = 0;
        length = *p++;
        if (length & 0x80) {
            numbered = 1;
            length &= 0x7F;
        }
        if (length == 0) {
            return 2;
        }
        number = 0;
        if (numbered) {
            dme_read_le16(p, &number);
            p += 2;
        }
        libc_memcpy(targets, p, length);
        p += length;
        dme_read_le16(p, &count);
        p += 2;
        libc_memcpy(data, p, count * 2);
        total = count;
        if (connection->data_callback != NULL) {
            handle = connection->session_id;
            connection->data_callback(connection->user_data, 0, 0, targets, length, number, data, total, 11);
            if (net_session_is_index_valid(handle) == 0) {
                return 0xCB23;
            }
        }
    }
    return 0;
}

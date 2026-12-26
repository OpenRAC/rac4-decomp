/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    u32 first;
    u32 second;
    u32 third;
} Values;

typedef struct {
    u32 id;
    u8 pad04[0x9C];
    void *user;
    u8 padA4[0x18];
    void (*notify)(void *, u32, Values *, u32);
} Session;

extern s32 dme_read_u8(u8 *, u8 *);
extern s32 dme_read_le16(u8 *, u16 *);
extern s32 dme_read_le32(u8 *, u32 *);
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);
extern s32 net_session_is_index_valid(u32);

/* Read a list of settings: a bitmap says which numbers follow, and each one is passed on to the session's listener. */
s32 net_session_handle_peer_query_list(Session *session, s32 type, u8 *data, u32 size) {
    u16 base = 0;
    u8 length;
    u8 bitmap[127];
    u32 words[1016];
    u16 firsts[1016];
    u16 seconds[1016];
    u16 thirds[1016];
    Values values;
    u32 count;
    u32 kind;
    u32 i;
    u32 bit;
    u16 number;

    libc_memset(bitmap, 0, sizeof(bitmap));
    libc_memset(words, 0, sizeof(words));
    libc_memset(firsts, 0, sizeof(firsts));
    libc_memset(seconds, 0, sizeof(seconds));
    libc_memset(thirds, 0, sizeof(thirds));
    kind = *data++;
    dme_read_u8(data, &length);
    data++;
    if (length & 0x80) {
        dme_read_le16(data, &base);
        data += 2;
        length &= 0x7F;
    }
    libc_memcpy(bitmap, data, length);
    data += length;
    count = 0;
    for (i = 0; i < length; i++) {
        for (bit = 0; bit < 8; bit++) {
            u8 mask = 1 << bit;

            if (bitmap[i] & mask) {
                number = base + (i * 8 + bit);
                if (kind == 0) {
                    dme_read_le32(data, &words[count]);
                    data += 4;
                }
                if (kind == 1) {
                    dme_read_le16(data, &firsts[count]);
                    data += 2;
                    dme_read_le16(data, &seconds[count]);
                    data += 2;
                    dme_read_le16(data, &thirds[count]);
                    data += 2;
                    if (session->notify != NULL) {
                        u32 id = session->id;

                        values.first = firsts[count];
                        values.second = seconds[count];
                        values.third = thirds[count];
                        session->notify(session->user, number, &values, 1);
                        if (net_session_is_index_valid(id) == 0) {
                            return 0xCB23;
                        }
                    }
                }
                count++;
            }
        }
    }
    return 0;
}

/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "net_session.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *net_default_server_password;
extern u32 libc_strlen(const char *);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 dme_read_u8(const u8 *, u8 *);
extern s32 dme_read_le16(const u8 *, u16 *);
extern s32 net_session_destroy(s32, s32);
extern s32 net_session_is_index_valid(u32);
extern s32 net_link_queue_message(NetSessionPeer *, s32, s32, u8 *, s32, s32);

/* Copies length bytes of text to the message. */
static inline void put_bytes(u8 *out, const char *text, u32 length) {
    libc_memcpy(out, text, length);
}

/* Answers a request of a session: checks the two lengths that the flags in the first byte announce and sends the flags back,
 * with the text at `net_default_server_password` if it is asked for. A length over 584 ends the session: returns 0xCB32, or 0xCB23 if the
 * session is gone after its callback. */
s32 net_session_handle_info_query(NetSession *session, s32 opcode, const u8 *data) {
    u8 flags;
    u8 message[592];
    u16 length;
    u8 *out = message;
    const u8 *in = data;
    s32 size;

    dme_read_u8(in, &flags);
    in++;
    if (flags & 2) {
        dme_read_le16(in, &length);
        in += 2;
        if (length > 584) {
            goto too_long;
        }
    }
    if (flags & 4) {
        dme_read_le16(in, &length);
        if (length > 584) {
too_long:
            if (session->fA4 != NULL) {
                u32 handle = session->f0;

                session->fA4(session->fA0, 0, 0, 0, 3);
                if (net_session_is_index_valid(handle) == 0) {
                    return 0xCB23;
                }
            }
            net_session_destroy(session->f64, 7);
            session->f8 = 11;
            return 0xCB32;
        }
    }
    {
        u8 mask = 0xF9;

        *out++ = flags & mask;
    }
    size = 1;
    if ((u8)(flags & 1)) {
        u32 count = libc_strlen(net_default_server_password);

        *out++ = count;
        put_bytes(out, net_default_server_password, count);
        size = count + 2;
    }
    return net_link_queue_message(session->f9C, 0x23, 0xFFFF, message, size, 0xC0);
}

/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 id;
    u8 pad04[4];
    s32 state;
    u8 pad0C[0x58];
    u32 self;
    u8 pad68[0x34];
    s32 connection;
    void *user;
    void (*error)(void *, u32, u32, u32, u32);
} Session;

extern s32 dme_read_u8(u8 *, u8 *);
extern s32 dme_read_le16(u8 *, u16 *);
extern void *libc_memcpy(void *, const void *, u32);
extern u32 libc_strlen(const char *);
extern s32 net_session_is_index_valid(u32);
extern s32 net_session_destroy(u32, s32);
extern s32 net_link_queue_message(s32, s32, s32, void *, s32, s32);
extern const char *net_default_server_password;

/* Answers a session query with its flags and the name; a limit that is too small closes the session. */
s32 net_session_handle_info_query(Session *session, s32 type, u8 *data, u32 size)
{
    u8 flags;
    u8 reply[592];
    u16 limit;
    u8 *in = data;
    u8 *out = reply;
    u32 length;
    u32 used;
    u8 named;
    u8 mask = 0xF9;

    dme_read_u8(in++, &flags);
    if (flags & 2) {
        dme_read_le16(in, &limit);
        in += 2;
        if (limit > 584) {
            goto fail;
        }
    }
    if (flags & 4) {
        dme_read_le16(in, &limit);
        if (limit > 584) {
fail:
            if (session->error != NULL) {
                u32 id = session->id;
                session->error(session->user, 0, 0, 0, 3);
                if (net_session_is_index_valid(id) == 0) {
                    return 0xCB23;
                }
            }
            net_session_destroy(session->self, 7);
            session->state = 11;
            return 0xCB32;
        }
    }
    *out++ = flags & mask;
    used = 1;
    named = flags & 1;
    if (named) {
        const char *name = net_default_server_password;
        length = libc_strlen(name);
        *out++ = length;
        libc_memcpy(out, net_default_server_password, length);
        used = length + 2;
    }
    return net_link_queue_message(session->connection, 0x23, 0xFFFF, reply, used, 0xC0);
}

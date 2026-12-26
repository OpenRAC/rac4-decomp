/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u32 session_id;
    u32 role;
    u8 pad8[0x14];
    u32 f1C;
    u8 pad20[0x18];
    u8 *user_data;
    s32 user_size;
    u8 pad40[0x5C];
    void *link;
} Req;

typedef struct {
    u8 pad0[0x48];
    s32 (*f48)(s32, s32, u8 *, u8 *, u8 *);
    u8 pad4C[0x2C];
    void (*f78)(u8 *, u8 *);
} Ops;

extern Ops *net_callbacks[];
extern void libc_memcpy(u8 *, u8 *, s32);
extern void *libc_memset(void *, s32, s32);
extern s32 dme_application_id(void);
extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_heap_free(s32 *arg0);
extern s32 dme_write_le32(u8 *p, u32 v);
extern s32 net_join_request_size(s32 arg0);
extern s32 net_link_queue_message(void *ctx, s32 type, s32 arg2, u8 *src, u32 len, s32 flags);
extern s32 net_session_uses_security(s32 session);

/* Builds and sends the join request: session value, a second 32-bit value, a 64-byte security
   block (zero when unused) and the caller's extra data. Uses type 0x15 or 0 depending on the
   role. */
s32 net_session_send_join_request(Req *session) {
    s32 result;
    s32 auth_error = 0;
    u8 *message = 0;
    u8 *user_data = session->user_data;
    s32 user_size = session->user_size;
    u8 a[0x40];
    u8 b[0x40];
    u8 c[0x40];
    u8 *cursor;
    u32 message_size;

    if (session->role >= 2) {
        return 2;
    }
    {
        message_size = net_join_request_size(user_size);
        result = dme_heap_calloc((s32 *)&message, message_size);
        if (result != 0) {
            return result;
        }
        {
            cursor = message;
            dme_write_le32(cursor, session->f1C);
            cursor += 4;
            dme_write_le32(cursor, dme_application_id());
            cursor += 4;
            if (net_session_uses_security(session->session_id) != 0) {
                if (net_callbacks[0] != 0) {
                    net_callbacks[0]->f78(a, b);
                }
                auth_error = net_callbacks[0]->f48(session->session_id & 0x7FFFFFFF, 0xFFFF, a, b, c) ? 0xCB30 : 0;
                libc_memcpy(cursor, c, 0x40);
            } else {
                libc_memset(cursor, 0, 0x40);
            }
            cursor += 0x40;
            if (user_data != 0 && user_size != 0) {
                libc_memcpy(cursor, user_data, user_size);
            }
            if (auth_error == 0) {
                auth_error = net_link_queue_message(session->link, session->role ? 0x15 : 0, 0xFFFF, message, message_size, 0xC0);
            }
            if (message != 0) {
                dme_heap_free((s32 *)&message);
            }
            return auth_error;
        }
    }
}

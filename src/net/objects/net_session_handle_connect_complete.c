/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef void (*Fn)(s32, s32, s32, s32, s32);

typedef struct Type1 {
    u32 f0;
    char _p4[4];
    s32 f8;
    char _pC[0x64 - 0xC];
    s32 f64;
    char _p68[4];
    u8 f6C;
    char _p6D[0x78 - 0x6D];
    s32 f78;
    char _p7C[0xA0 - 0x7C];
    s32 fA0;
    Fn fA4;
} Type1;

extern s32 dme_read_le16(u8 *arg0, u16 *arg1);
extern s32 net_session_is_index_valid(u32 i);

/* Reads a 16-bit value from the message, stores it, marks the session connected (state 8) and
   reports it through the state callback. */
s32 net_session_handle_connect_complete(Type1 *session, s32 arg1, u8 *data, u32 size) {
    s32 result = 0xCB20;
    u32 one = 1;
    u16 value;
    u32 id;

    if (size > one) {
        dme_read_le16(data, &value);
        session->f78 = value;
        if (session->f6C == 0) {
            session->f78 = one;
        }
        session->f8 = 8;
        if (session->fA4 != 0) {
            id = session->f0;
            session->fA4(session->fA0, 1, session->f64, session->f78, 0);
            if (net_session_is_index_valid(id) == 0) {
                result = 0xCB23;
                goto end;
            }
        }
        result = 0;
    }
end:
    return result;
}

/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "net_session.h"

extern char *D_0016953C;
extern u32 func_0011AB04(const char *);
extern void *func_0011A370(void *, const void *, u32);
extern s32 func_01EA9800(const u8 *, u8 *);
extern s32 func_01EA9850(const u8 *, u16 *);
extern s32 func_01EC3700(s32, s32);
extern s32 func_01EC51F8(u32);
extern s32 func_01EC5618(NetSessionPeer *, s32, s32, u8 *, s32, s32);

/* Copies length bytes of text to the message. */
static inline void put_bytes(u8 *out, const char *text, u32 length) {
    func_0011A370(out, text, length);
}

/* Answers a request of a session: checks the two lengths that the flags in the first byte announce and sends the flags back,
 * with the text at D_0016953C if it is asked for. A length over 584 ends the session: returns 0xCB32, or 0xCB23 if the
 * session is gone after its callback. */
s32 func_01EC8290(NetSession *session, s32 opcode, const u8 *data) {
    u8 flags;
    u8 message[592];
    u16 length;
    u8 *out = message;
    const u8 *in = data;
    s32 size;

    func_01EA9800(in, &flags);
    in++;
    if (flags & 2) {
        func_01EA9850(in, &length);
        in += 2;
        if (length > 584) {
            goto too_long;
        }
    }
    if (flags & 4) {
        func_01EA9850(in, &length);
        if (length > 584) {
too_long:
            if (session->fA4 != NULL) {
                u32 handle = session->f0;

                session->fA4(session->fA0, 0, 0, 0, 3);
                if (func_01EC51F8(handle) == 0) {
                    return 0xCB23;
                }
            }
            func_01EC3700(session->f64, 7);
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
        u32 count = func_0011AB04(D_0016953C);

        *out++ = count;
        put_bytes(out, D_0016953C, count);
        size = count + 2;
    }
    return func_01EC5618(session->f9C, 0x23, 0xFFFF, message, size, 0xC0);
}

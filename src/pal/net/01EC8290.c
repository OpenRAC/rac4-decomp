/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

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

extern s32 func_01EA9800(u8 *, u8 *);
extern s32 func_01EA9850(u8 *, u16 *);
extern void *func_0011A370(void *, const void *, u32);
extern u32 func_0011AB04(const char *);
extern s32 func_01EC51F8(u32);
extern s32 func_01EC3700(u32, s32);
extern s32 func_01EC5618(s32, s32, s32, void *, s32, s32);
extern const char *D_001695BC;

/* Answers a session query with its flags and the name; a limit that is too small closes the session. */
s32 func_01EC8290(Session *session, s32 type, u8 *data, u32 size)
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

    func_01EA9800(in++, &flags);
    if (flags & 2) {
        func_01EA9850(in, &limit);
        in += 2;
        if (limit > 584) {
            goto fail;
        }
    }
    if (flags & 4) {
        func_01EA9850(in, &limit);
        if (limit > 584) {
fail:
            if (session->error != NULL) {
                u32 id = session->id;
                session->error(session->user, 0, 0, 0, 3);
                if (func_01EC51F8(id) == 0) {
                    return 0xCB23;
                }
            }
            func_01EC3700(session->self, 7);
            session->state = 11;
            return 0xCB32;
        }
    }
    *out++ = flags & mask;
    used = 1;
    named = flags & 1;
    if (named) {
        const char *name = D_001695BC;
        length = func_0011AB04(name);
        *out++ = length;
        func_0011A370(out, D_001695BC, length);
        used = length + 2;
    }
    return func_01EC5618(session->connection, 0x23, 0xFFFF, reply, used, 0xC0);
}

/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/net.h"

typedef struct {
    u8 pad0[0x6C];
    u8 f6C;
    u8 pad6D[0x2F];
    s32 f9C;
} Type1;
extern s32 func_01EC3460();
extern s32 func_01EC5618(s32, s32, s32, u8 *, s32, s32);
extern void func_01EC3498(void);

/* Under the lock, stores a mode byte below 0x10 in the session and sends it as a one-byte
   message of type 0xD. */
s32 func_01EC3EC8(s32 index, u8 mode) {
    u8 payload;
    s32 err;
    s32 result;
    Type1 *session;

    err = func_01EC3460();
    if (err != 0) {
        return err;
    }
    result = 2;
    if ((mode & 0xF0) == 0) {
        session = (Type1 *)net_session_find(index);
        if (session != 0) {
            session->f6C = mode;
            payload = mode;
            result = func_01EC5618(session->f9C, 0xD, 0xFFFF, &payload, 1, 0x40);
        }
    }
    func_01EC3498();
    return result;
}

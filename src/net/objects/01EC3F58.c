/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 pad0[0x6C];
    u8 flags;
} Session;

extern s32 net_session_lock(void);
extern s32 net_session_unlock(void);
extern Session *net_session_find(u32 handle);
extern s32 net_session_send_flags(u32 handle, u8 flags);

/* Turns the two low bits of a session's flags on or off, under the lock. Returns 2 for an unknown handle. */
s32 func_01EC3F58(u32 handle, s32 enable) {
    s32 err = net_session_lock();
    s32 result;
    s32 ret;
    Session *session;

    if (err != 0) {
        ret = err;
    } else {
        result = 2;
        session = net_session_find(handle);
        if (session != NULL) {
            u8 flags = session->flags;

            if (enable) {
                if ((u8)(flags & 1) == 0) {
                    flags |= 3;
                }
            } else {
                if ((u8)(flags & 1) != 0) {
                    flags &= 0xFC;
                }
            }
            result = net_session_send_flags(handle, flags);
        }
        net_session_unlock();
        ret = result;
    }
    return ret;
}

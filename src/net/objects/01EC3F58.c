/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 pad0[0x6C];
    u8 flags;
} Session;

extern s32 func_01EC3460(void);
extern s32 func_01EC3498(void);
extern Session *net_session_find(u32 handle);
extern s32 func_01EC3EC8(u32 handle, u8 flags);

/* Turns the two low bits of a session's flags on or off, under the lock. Returns 2 for an unknown handle. */
s32 func_01EC3F58(u32 handle, s32 enable) {
    s32 err = func_01EC3460();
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
            result = func_01EC3EC8(handle, flags);
        }
        func_01EC3498();
        ret = result;
    }
    return ret;
}

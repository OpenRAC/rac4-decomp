/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/net.h"

extern s32 net_session_lock(void);
extern s32 net_session_unlock(void);
/* Under the lock, opens a session from the options and returns its id through the first
   argument. */
s32 net_session_create(u32 *out, const NetSessionOptions *options) {
    s32 lock_result = net_session_lock();
    s32 r;
    if (lock_result != 0) {
        r = lock_result;
    } else {
        r = net_session_open(out, options);
        net_session_unlock();
    }
    return r;
}

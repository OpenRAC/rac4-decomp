/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

s32 net_session_lock(void);
void net_session_unlock(void);
void net_session_free(s32, s32);
/* Under the lock, closes and frees the session, passing the disconnect reason. */
s32 net_session_destroy(s32 index, s32 reason) {
    s32 result = net_session_lock();
    if (result != 0) {
        return result;
    }
    net_session_free(index, reason);
    net_session_unlock();
    return 0;
}

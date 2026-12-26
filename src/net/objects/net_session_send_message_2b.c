/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/net.h"

s32 net_session_lock(void);
void net_session_unlock(void);
s32 net_link_send_command(s32, s32, s32, s32);

/* Under the lock, sends an empty message of type 0x2B on the session's main link. */
s32 net_session_send_message_2b(s32 index)
{
    s32 lock_result;
    s32 result;
    void *session;

    lock_result = net_session_lock();
    if (lock_result != 0)
        return lock_result;
    result = 2;
    session = (void *)net_session_find(index);
    if (session != NULL)
        result = net_link_send_command(*(s32 *)((char *)session + 0x9C), 0, 0, 0x2B);
    net_session_unlock();
    return result;
}

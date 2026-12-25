/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/net.h"

s32 func_01EC3460(void);
void func_01EC3498(void);
s32 func_01EC7920(s32, s32, s32, s32);

/* Under the lock, sends an empty message of type 0x2B on the session's main link. */
s32 func_01EC7CD0(s32 index)
{
    s32 lock_result;
    s32 result;
    void *session;

    lock_result = func_01EC3460();
    if (lock_result != 0)
        return lock_result;
    result = 2;
    session = (void *)net_session_find(index);
    if (session != NULL)
        result = func_01EC7920(*(s32 *)((char *)session + 0x9C), 0, 0, 0x2B);
    func_01EC3498();
    return result;
}

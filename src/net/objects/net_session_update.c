/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"
#include "names/net.h"

extern s32 func_01EC3460(void);
extern s32 func_01EC3498(void);
extern s32 net_session_update_by_index(u32, s32);

/* Under the lock, updates one session; a non-zero second argument also processes incoming
   messages. */
s32 net_session_update(s32 index, s32 process_incoming)
{
    s32 lock_result = func_01EC3460();
    s32 result;

    if (lock_result != 0) {
        return lock_result;
    }
    result = net_session_update_by_index(index, process_incoming);
    func_01EC3498();
    return result;
}

/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_session_lock();
extern s32 net_session_unlock(void);
extern s32 net_session_update_by_index(u32, s32);
extern s32 net_session_is_index_valid(u32);
extern u32 net_session_count;

/* Under the lock, updates every valid session and stops at the first error. */
s32 net_session_update_all(s32 process_incoming)
{
    s32 result = 0;
    s32 lock_result = net_session_lock();
    u32 i;

    if (lock_result != 0) {
        return lock_result;
    }
    i = 0;
    if (net_session_count != 0) {
        do {
            if (net_session_is_index_valid(i) != 0) {
                result = net_session_update_by_index(i, process_incoming);
            }
            i++;
        } while (i < net_session_count && result == 0);
    }
    net_session_unlock();
    return result;
}

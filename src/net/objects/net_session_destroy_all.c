/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_session_lock();
extern s32 net_session_free(u32 i, s32 a1);
extern void net_session_unlock();
extern u32 net_session_count;

/* Reset every entry of the global table and then the table itself. */
s32 net_session_destroy_all(void)
{
    s32 r = net_session_lock();
    u32 i;

    if (r != 0) {
        return r;
    }
    for (i = 0; i < net_session_count; i++) {
        net_session_free(i, 0);
    }
    net_session_unlock();
    return 0;
}

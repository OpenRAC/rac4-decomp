/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 *net_session_table;
extern u32 net_session_count;
/* Returns the session pointer in this table slot, or 0 when out of range. */
s32 net_session_get(u32 index) {
    if (net_session_table == 0) {
        return 0;
    }
    if (index >= net_session_count) {
        return 0;
    }
    return net_session_table[index];
}

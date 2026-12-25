/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 *net_session_table;
extern u32 net_session_count;
s32 net_session_is_valid(s32);
/* Returns whether the session in this table slot is valid. */
s32 net_session_is_index_valid(u32 index) {
    if (net_session_table == 0) {
        return 0;
    }
    if (index >= net_session_count) {
        return 0;
    }
    return net_session_is_valid(net_session_table[index]);
}

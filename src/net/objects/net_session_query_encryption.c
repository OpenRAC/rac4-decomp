/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct NetCallbacks NetCallbacks;
struct NetCallbacks {
    char _p0[0x3C];
    s32 (*query_encryption)();
};

extern NetCallbacks *net_callbacks;

/* Asks the game's hook about this session; returns its answer, or 0 without hooks. Probably
   whether security is in use. */
s32 net_session_query_encryption(s32 session_id) {
    s32 result;

    if (net_callbacks != NULL) {
        result = net_callbacks->query_encryption(session_id & 0x7FFFFFFF, 0xFFFF, 0, 0);
    } else {
        result = 0;
    }
    return result;
}

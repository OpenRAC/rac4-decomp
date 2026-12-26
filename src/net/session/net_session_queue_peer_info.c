/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct NetSession NetSession;

struct NetSession {
    char _p0[0x184];
    u8 *peers;
    char _p188[0x19C - 0x188];
    u16 peer_capacity;
};

/* Marks peer about_index in peer arg1's pending bit set and counts it, unless already marked. Returns 2
   for bad arguments. */
s32 net_session_queue_peer_info(NetSession *session, u16 peer_index, u16 about_index) {
    u32 a1 = peer_index;
    u32 a2 = about_index;
    u16 n;
    u32 *bits;
    u32 mask;
    u32 v;
    u32 i;

    if (session == NULL) {
        return 2;
    }
    n = session->peer_capacity;
    if (a1 >= n) {
        return 2;
    }
    if (a2 >= n) {
        return 2;
    }
            bits = *(u32 **)((u8 *)session->peers + ((a1 * 5) << 4) + 0x4C);
            mask = 1 << (a2 & 0x1F);
            i = (a2 >> 5) + 1;
            v = bits[i];
            if (!(mask & v)) {
                bits[i] = v | mask;
                bits[0]++;
            }
    return 0;
}

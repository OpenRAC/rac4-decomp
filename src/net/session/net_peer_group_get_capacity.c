/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 f0[0x19C]; u16 capacity; } NetPeerGroup;
/* Reads the halfword into a word output, or returns 2 for null pointers. */
s32 net_peer_group_get_capacity(NetPeerGroup *arg0, s32 *arg1) {
    if (arg1 == NULL) return 2;
    *arg1 = 0;
    if (arg0 == NULL) return 2;
    *arg1 = arg0->capacity;
    return 0;
}

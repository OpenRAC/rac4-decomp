/* cflags: -Os */
#include "common.h"
#include "names/net.h"

typedef struct { u8 f0[0x1CC]; u16 group_id; } NetPeerGroup;
/* Reads the halfword at offset 0x1CC when both pointers are valid. */
s32 net_peer_group_get_id(NetPeerGroup *arg0, u16 *arg1) {
    if (arg1 == NULL) return 2;
    *arg1 = 0;
    if (arg0 == NULL) return 2;
    *arg1 = arg0->group_id;
    return 0;
}

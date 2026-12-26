/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 f0[0x1A2]; u16 host_index; } NetPeerGroup;
/* Copies the halfword when both pointers are valid. */
s32 net_peer_group_get_host_index(NetPeerGroup *arg0, u16 *arg1) {
    if (arg1 == NULL) return 2;
    if (arg0 == NULL) return 2;
    *arg1 = arg0->host_index;
    return 0;
}

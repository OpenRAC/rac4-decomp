/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x84]; s32 f84, f88, f8C, f90; } PeerDriver;
extern PeerDriver *D_00167F40;
void net_peer_group_ops_init(s32 *);
void net_init_api(void);
/* Fills the two handler tables and stores four words from a (in the order 0, 1, 3, 2) at 0x84 to
   0x90 of the second one. Returns 0. */
s32 net_peer_group_api_init(s32 *callbacks) {
    net_peer_group_ops_init(callbacks);
    net_init_api();
    if (D_00167F40 != 0) {
        D_00167F40->f84 = callbacks[0];
        D_00167F40->f88 = callbacks[1];
        D_00167F40->f8C = callbacks[3];
        D_00167F40->f90 = callbacks[2];
    }
    return 0;
}

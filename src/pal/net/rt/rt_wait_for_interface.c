/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00161BC8. */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 seconds;
    u32 microseconds;
} DmeTime;

extern s32 rt_interface_id;
extern s32 D_001B26C0__pal[];
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet_pal[];
extern s32 net_rpc_list_interfaces(void *, s32 *, void *, s32);
extern s32 net_rpc_interface_control(void *, void *, s32, s32, void *, u32);
extern s32 net_clock_get(DmeTime *);
extern s32 func_01EAB2A0(DmeTime *, u32 *);
extern s32 net_clock_busy_wait(u32);

s32 rt_wait_for_interface(void) {
    DmeTime timer;
    s32 flags;
    u32 elapsed;
    s32 count;
    s32 i;
    s32 found;
    s32 id;
    s32 ret;

    found = 0;
    elapsed = 0;
    count = net_rpc_list_interfaces(rt_network_rpc_client, (s32 *)rt_network_rpc_packet_pal, D_001B26C0__pal, 0x20);
    ret = 50000;
    if (count > 0) {
        net_clock_get(&timer);
    retry:
        for (i = 0; i < count; i++) {
            id = D_001B26C0__pal[i];
            if (net_rpc_interface_control(rt_network_rpc_client, rt_network_rpc_packet_pal, id, 8, &flags, 4) != 0) {
                return 50000;
            }
            if ((flags & 3) == 3) {
                found = 1;
                rt_interface_id = id;
                break;
            }
        }
        if (!found) {
            func_01EAB2A0(&timer, &elapsed);
            if (elapsed > 0x17318) {
                return 50000;
            }
            net_clock_busy_wait(2);
            goto retry;
        }
        ret = 0;
    }
    return ret;
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern s32 rt_interface_id_list[];
extern s32 rt_interface_id[];
extern s32 net_rpc_list_interfaces(void *, void *, void *, s32);
extern s32 net_rpc_interface_control(void *, void *, s32, s32, void *, s32);
extern s32 net_clock_get(void *);
extern s32 net_clock_elapsed_ms(void *, u32 *);
extern s32 net_clock_busy_wait(u32);

/* Waits until one of the listed ids reports state 3 and keeps it, giving up after a time limit. */
s32 rt_wait_for_interface(void)
{
    s32 timer[4];
    s32 info;
    u32 elapsed = 0;
    s32 n;
    s32 i;
    s32 found = 0;

    n = net_rpc_list_interfaces(rt_network_rpc_client, rt_network_rpc_packet, rt_interface_id_list, 0x20);
    if (n <= 0) {
        return 0xC350;
    }
    net_clock_get(timer);
    while (!found) {
        for (i = 0; i < n; i++) {
            s32 id = rt_interface_id_list[i];
            if (net_rpc_interface_control(rt_network_rpc_client, rt_network_rpc_packet, id, 8, &info, 4) != 0) {
                return 0xC350;
            }
            if ((info & 3) == 3) {
                rt_interface_id[0] = id;
                found = 1;
                break;
            }
        }
        if (found) {
            break;
        }
        net_clock_elapsed_ms(timer, &elapsed);
        if (elapsed > 0x17318) {
            return 0xC350;
        }
        net_clock_busy_wait(2);
    }
    return 0;
}

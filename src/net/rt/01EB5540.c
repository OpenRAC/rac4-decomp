/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

extern s32 rt_network_started[];
extern s32 rt_network_rpc_client[];
extern s32 rt_network_rpc_packet[];

s32 func_01E9CFD0(s32 *a0, s32 *a1, s32 a2, s32 a3, s32 *a4, s32 a5);

/* Calls func_01E9CFD0 on socket `socket` with arg1 and stores its non-negative result in *out_count.
   Returns 0, 5 when the network is down, 2 for a bad socket or 0xC350 on failure. */
s32 func_01EB5540(s32 socket, s32 arg1, s32 *out_count)
{
    s32 status = 0;
    s32 result;

    if (!rt_network_started[0]) {
        return 5;
    }
    if (socket < 0) {
        return 2;
    }
    *out_count = 0;
    result = func_01E9CFD0(rt_network_rpc_client, rt_network_rpc_packet, socket, arg1, &status, 0);
    if (result < 0) {
        return 0xC350;
    }
    *out_count = result;
    return 0;
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 net_rpc_sequence_counter[];

/* Returns the id given, or for -1 the next value of a running sequence that skips 0. */
u32 net_rpc_sequence_id(u32 id) {
    if (id >= 0xFFFFFFFF) {
        if (net_rpc_sequence_counter[0] == 0xFFFFFFFF) {
            net_rpc_sequence_counter[0] = 0;
        }
        net_rpc_sequence_counter[0] = net_rpc_sequence_counter[0] + 1;
        return net_rpc_sequence_counter[0];
    }
    return id;
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

extern u8 rt_network_rpc_client[];
extern s32 func_01E9D390(void *);
// Invokes the worker with the fixed address and returns zero.
s32 func_01EB4FF0(void) {
    func_01E9D390(rt_network_rpc_client);
    return 0;
}

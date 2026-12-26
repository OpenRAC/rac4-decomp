/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_rpc_call(void *,s32,void *,s32,s32);
/* Reads a value using the requested command. */
s32 net_rpc_start_stack(void *a,s32 *p)
{
    if(net_rpc_call(a,30,p,0,4)<0) return -0x21e;
    return *p;
}

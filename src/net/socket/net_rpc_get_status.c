#include "common.h"
#include "names/net.h"
/* The observed caller supplies a context address. This stub does not inspect it. */
s32 net_rpc_get_status(void *context)
{
    return 0;
}

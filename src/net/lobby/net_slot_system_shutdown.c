/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void net_free_scratch(void);
extern s32 net_slot_close_all(void);

/* Frees the scratch buffer and closes all slots. */
s32 net_slot_system_shutdown(void)
{
    net_free_scratch();
    return net_slot_close_all();
}

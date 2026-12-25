/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void net_free_scratch(void);
extern s32 func_01ED9358(void);

/* Frees the scratch buffer and closes all slots. */
s32 func_01ED94A8(void)
{
    net_free_scratch();
    return func_01ED9358();
}

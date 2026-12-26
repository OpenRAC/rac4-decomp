/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *,s32,s32);
/* Initializes a nonnull record. */
s32 dme_default_peer_settings(s32 *p)
{
    s32 r=0x17;
    if(p){libc_memset(p,0,0x10);
    p[3]=0x10000;
    r=0;
} return r;
}

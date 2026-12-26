/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, s32);
/* Initializes and serializes a word. */
void rt_socket_address_set_ipv4(u8 *p, u32 x)
{
    libc_memset(p,0,0x10);
    *(u32 *)p=0;
    p[7]=x;
    p[5]=x>>16;
    p[6]=x>>8;
    p[4]=x>>24;
}

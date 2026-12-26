/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 ip; s32 f4; } PlatformAddressText;
extern void dme_print_ipv4(u8 *, u32);
/* Format the first word and return the destination. */
u8 *rt_platform_address_to_string(u8 *p, PlatformAddressText value)
{
    dme_print_ipv4(p, value.ip);
    return p;
}

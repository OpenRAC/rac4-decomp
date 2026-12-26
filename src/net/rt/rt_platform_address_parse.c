/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern u32 dme_pack_ipv4(char *);
/* Parse a value into the output word. */
s32 rt_platform_address_parse(u32 *out, char *p)
{
    *out = dme_pack_ipv4(p);
    return 0;
}

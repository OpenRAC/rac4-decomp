/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char net_id_table_short[];
extern s32 libc_memset(char *p, s32 fill, s32 n);
extern s32 net_endpoint_create(char *buf, char *obj);

/* Publish the object into the 0x108 buffer and hand the id back through OUT. */
s32 net_endpoint_create_in_table(char *p, s32 *out)
{
    char *buf;
    s32 r;

    if (p == 0) {
        return 2;
    }
    buf = net_id_table_short;
    r = libc_memset(buf, 0, 0x108);
    *(s32 *)(p + 0x24) = 1;
    r = net_endpoint_create(buf, p);
    if (r == 0) {
        *out = *(s32 *)buf;
    }
    return r;
}

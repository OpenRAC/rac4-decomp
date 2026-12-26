/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "net_address.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { u8 bytes[16]; } Full;
typedef struct { u8 bytes[8]; } Short;
typedef struct {
    u32 kind;
    union { Full full; Short address; } data;
    u32 port;
} Endpoint;
extern void *libc_memset(void *, s32, s32);

/* Store the address representation for the selected endpoint kind. */
s32 dme_address_set_text(Endpoint *out, u32 kind, const void *data, u16 port, u16 extra)
{
    Short address;
    s32 result = 0;

    if (!out)
        return 0x17;
    if (!data)
        return 0x17;
    libc_memset(out, 0, sizeof(*out));
    out->kind = kind;
    out->port = port;
    switch (kind) {
    case 1:
    case 2:
    case 3:
        out->data.full = *(const Full *)data;
        break;
    case 4:
    case 5:
        rt_address_parse(&address, data);
        out->data.address = address;
        break;
    case 6:
    case 7:
        rt_address_parse(&address, data);
        out->data.address = address;
        out->port = ((u32)extra << 16) | port;
        break;
    case 0:
    case 8:
    default:
        result = 0x17;
        break;
    }
    return result;
}

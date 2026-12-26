/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u8 b[8];
} NetAddr8;

typedef struct {
    u8 b[16];
} NetAddr16;

typedef struct {
    u32 kind;
    union {
        NetAddr8 a8;
        NetAddr16 a16;
    } addr;
    u32 port;
} NetEndpoint;

typedef struct {
    s32 f0;
    s32 f4;
} BinaryAddress;

extern void libc_memset(void *, s32, s32);
extern s32 rt_address_format(u8 *out, BinaryAddress value);

/* Clears the endpoint ep and fills it from the address src of the given kind; returns 0, or 0x17 for a bad argument or kind. */
s32 dme_address_set_binary(NetEndpoint *ep, u32 kind, void *src, u16 port, u16 scope)
{
    BinaryAddress value;
    s32 err = 0;

    if (ep == 0) {
        return 0x17;
    }
    if (src == 0) {
        return 0x17;
    }
    libc_memset(ep, 0, sizeof(NetEndpoint));
    ep->kind = kind;
    ep->port = port;
    switch (kind) {
    case 1:
    case 2:
    case 3:
        /* src may be unaligned: copy the 8-byte address before passing it on. */
        __builtin_memcpy(&value, src, 8);
        rt_address_format((u8 *)&ep->addr, value);
        break;
    case 4:
    case 5:
        ep->addr.a16 = *(NetAddr16 *)src;
        break;
    case 6:
    case 7:
        ep->addr.a16 = *(NetAddr16 *)src;
        ep->port = (scope << 16) | port;
        break;
    case 0:
    case 8:
    default:
        err = 0x17;
        break;
    }
    return err;
}

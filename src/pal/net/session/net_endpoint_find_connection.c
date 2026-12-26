/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { s32 f0; s32 f4; } Type1;
typedef struct Sock {
    s32 state;
    char _p4[4];
    Type1 addr;
    s32 port;
    char _p14[0x4A];
    u16 id;
    s32 peer_id;
    char _p64[0x28];
    struct Sock *next;
} Sock;
typedef struct { char _p0[0xC]; Sock *list; } SockCtx;
extern s32 rt_addresses_equal(Type1, Type1);
extern s32 net_allow_address_rebind;

/* Finds the socket in ctx->list matching addr, port and the 10-bit id of *hdr; id 0 retargets a listening socket. */
Sock *net_endpoint_find_connection(SockCtx *ctx, u16 *hdr, Type1 addr, s32 port) {
    Sock *s;
    Sock *found = 0;
    u16 flags;
    u32 id;

    if (ctx == 0) {
        return 0;
    }
    flags = *hdr & 0xFC00;
    if ((*hdr & 0x3FF) == 0) {
        s32 dup = 0;
        Sock *best = 0;
        for (s = ctx->list; s != 0; s = s->next) {
            if (s->state == 10 && rt_addresses_equal(addr, s->addr) != 0 && s->id != 0) {
                if (port == s->port) {
                    dup = 1;
                } else {
                    best = s;
                }
            }
        }
        if (dup != 0 || best == 0) {
            return 0;
        }
        if (net_allow_address_rebind != 0) {
            best->port = port;
        }
        return 0;
    }
    s = ctx->list;
    while (s != 0) {
        if (s->state == 0 || rt_addresses_equal(addr, s->addr) == 0 || port != s->port) {
            s = s->next;
            continue;
        }
        id = *hdr & 0x3FF;
        if (id == s->id) {
            return s;
        }
        if (id == s->peer_id) {
            return s;
        }
        if ((s->state == 9 || s->state == 10) && (flags & 0x800) && (id == 0 || s->id == 0)) {
            found = s;
        }
        s = s->next;
    }
    if (found != 0) {
        return found;
    }
    s = ctx->list;
    while (s != 0) {
        if (s->state == 0 || rt_addresses_equal(addr, s->addr) == 0) {
            s = s->next;
            continue;
        }
        id = *hdr & 0x3FF;
        if (id == s->id) {
            return s;
        }
        if (id == s->peer_id) {
            return s;
        }
        if ((s->state == 9 || s->state == 10) && (flags & 0x800) && (id == 0 || s->id == 0)) {
            found = s;
        }
        s = s->next;
    }
    return found;
}

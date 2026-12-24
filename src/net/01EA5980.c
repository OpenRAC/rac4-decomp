/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"

typedef NetAddressWords Id;

typedef struct Ent {
    void *p;
    s32 len;
} Ent;

typedef struct Q {
    Ent ent[8];
    u32 f40;
    s32 f44;
} Q;

typedef struct Ctx {
    s32 f0;
    NetAddressBytes f4;
    s32 fC;
} Ctx;

typedef struct Iface {
    u8 pad0[0x84];
    s32 f84;
} Iface;

typedef struct Reply {
    s32 f0;
    NetConfiguredAddressValue f4;
} Reply;

extern Ctx *D_00167EFC;
extern Iface *D_00167F40;
extern s32 func_01EA0218(NetConfiguredAddressValue *a);
extern s32 func_01EA0BA0(Id *out);
extern s32 func_01EA0D10(Id id, s32 arg, u32 kind, u32 val, Q *q);
extern s32 func_01EA4570(u32 index);
extern s32 func_01EA4A38(u8 *entry, s32 *found);

static __inline__ void queue_add(Q *q, void *p, s32 len) {
    s32 i = q->f44;

    if (i < 8) {
        q->ent[i].len = len;
        q->ent[i].p = p;
        q->f40 = q->f40 + len;
        q->f44 = q->f44 + 1;
    }
}

// Answers a request for the current host: sends the interface's number and the configured address, if the request names this session.
s32 func_01EA5980(s32 a0, s32 a1, s32 a2, s32 *request) {
    Id id;
    Q q;
    Reply reply;
    s32 found = 0;
    s32 arg;
    Ctx *host;

    if (func_01EA4A38((u8 *)func_01EA4570(0), &found) != 0) {
        return 4;
    }
    func_01EA0BA0(&id);
    host = D_00167EFC;
    if ((host->fC == 0 && found == 0) || request[0] != host->f0) {
        return 4;
    }
    arg = D_00167F40 != NULL ? D_00167F40->f84 : 0;
    if (host->fC != 0) {
        reply.f4.bytes = host->f4;
    } else {
        func_01EA0218(&reply.f4);
    }
    if (found != 0) {
        reply.f0 = arg;
    } else {
        reply.f0 = D_00167EFC->fC;
    }
    q.f44 = 0;
    q.f40 = 0;
    queue_add(&q, &reply, sizeof(reply));
    func_01EA0D10(id, arg, 0, 0x14, &q);
    return 4;
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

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

extern Ctx *dme_runtime;
extern Iface *D_00167F40;
extern s32 dme_local_address(NetConfiguredAddressValue *a);
extern s32 func_01EA0BA0(Id *out);
extern s32 dme_send_address_record(Id id, s32 arg, u32 kind, u32 val, Q *q);
extern s32 dme_connection_at(u32 index);
extern s32 dme_is_local_host(u8 *entry, s32 *found);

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
s32 func_01EA5980(s32 a0, s32 a1, s32 a2, s32 *payload) {
    Id id;
    Q q;
    Reply answer;
    s32 is_host = 0;
    s32 port;
    Ctx *runtime;

    if (dme_is_local_host((u8 *)dme_connection_at(0), &is_host) != 0) {
        return 4;
    }
    func_01EA0BA0(&id);
    runtime = dme_runtime;
    if ((runtime->fC == 0 && is_host == 0) || payload[0] != runtime->f0) {
        return 4;
    }
    port = D_00167F40 != NULL ? D_00167F40->f84 : 0;
    if (runtime->fC != 0) {
        answer.f4.bytes = runtime->f4;
    } else {
        dme_local_address(&answer.f4);
    }
    if (is_host != 0) {
        answer.f0 = port;
    } else {
        answer.f0 = dme_runtime->fC;
    }
    q.f44 = 0;
    q.f40 = 0;
    queue_add(&q, &answer, sizeof(answer));
    dme_send_address_record(id, port, 0, 0x14, &q);
    return 4;
}

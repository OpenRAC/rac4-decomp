/* cflags: @ee296 -O2 -G0 */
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
    u8 pad0[0x14];
    s32 f14;
} Ctx;

typedef struct Vt {
    u8 pad0[0x4C];
    s32 (*f4C)(s32, Id, s32, Q *);
} Vt;

extern Ctx *dme_runtime[];
extern Vt *D_00167F40[];

/* Sends a payload list to an address, adding a two-byte header with the group and message id and
   removing it afterwards. Returns 0, 0x17 on bad arguments, 0x1F when too large or 0x25 on a
   send error. */
s32 dme_send_address_record(Id address, s32 port, u32 group, u32 message_id, Q *segments) {
    u8 header[2];
    s32 r;
    s32 n;
    s32 k;
    s32 i;

    if (group >= 6) {
        return 0x17;
    }
    if (message_id >= 0x100) {
        return 0x17;
    }
    if (segments == NULL) {
        return 0x17;
    }
    if (segments->f40 == 0) {
        return 0x17;
    }
    if (segments->f40 >= 0x1FF) {
        return 0x1F;
    }
    if (func_01EA8BA0(address) != 0) {
        return 0x17;
    }
    header[0] = group;
    header[1] = message_id;
    i = segments->f44;
    if (i < 8) {
        segments->ent[i].len = 2;
        segments->ent[i].p = header;
        segments->f40 = segments->f40 + 2;
        segments->f44 = segments->f44 + 1;
    }
    n = D_00167F40[0]->f4C(dme_runtime[0]->f14, address, port, segments);
    k = segments->f44 - 1;
    r = n == 0 ? 0 : 0x25;
    segments->f44 = k;
    segments->f40 = segments->f40 - segments->ent[k].len;
    return r;
}

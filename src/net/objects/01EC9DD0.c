/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 f0; u8 f4; s32 f8; s32 fC; char _p10[0x24]; s32 f34; s32 f38; u16 *f3C; } Req;
typedef struct { s32 w[12]; } Out;
extern s32 func_01EC9CB0(s32);
extern void *libc_memset(void *, s32, u32);
extern void dme_route_message(Req *, Out *, s32);
/* Frees the object locally and sends a removal message (type 10) with its id to everyone. */
s32 func_01EC9DD0(u32 id) {
    Req req;
    Out result;
    u16 removed_id[1];
    if (id >= ((NetTransferRecordTable *)net_object_context)->f100) {
        return 0x17;
    }
    if (net_context.f138 == 0) {
        return 8;
    }
    func_01EC9CB0(id);
    removed_id[0] = id;
    libc_memset(&req, 0, sizeof(req));
    req.f0 = (s32)net_context.f138;
    req.f4 = 0x50;
    req.fC = -1;
    req.f34 = 0x100;
    req.f8 = 10;
    req.f38 = 2;
    req.f3C = removed_id;
    dme_route_message(&req, &result, 0);
    return 0;
}

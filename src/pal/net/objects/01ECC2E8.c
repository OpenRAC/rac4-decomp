/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
/* The caller only matches when the record lookup is compiled in the same file. */
#include "net_transfer_record.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct { u8 pad[0x100]; u32 count; u8 rest[0x74]; s32 *groups; } Table;
typedef struct { u8 pad[0x404]; s32 id; s32 f408; u8 rest[0x54]; s32 f460; } GroupContext;
typedef struct {
    GroupContext *obj;
    u8 f4, pad[3];
    s32 sub, id;
    u8 rest[0x24];
    s32 f34, f38;
    u8 *data;
} Req_40;
typedef struct { u8 data[0x30]; } Res_30;
extern Table *D_00167FB8;
extern GroupContext *D_001B7410;
extern void *libc_memset(void *, s32, u32);
extern s32 dme_route_message(Req_40 *, Res_30 *, s32);

Ent *func_01EC9A08__pal(u32 index) {
    return func_01EC9A28(index);
}

void func_01ECC2E8__pal(s32 id, u32 index) {
    Req_40 q;
    Res_30 res;
    s32 group;
    u8 data[1];
    Ent *entry;
    GroupContext *ctx;
    if (index >= D_00167FB8->count) return;
    ctx = D_001B7410;
    if (!ctx) return;
    entry = func_01EC9A08__pal(index);
    if (!entry) return;
    if (func_01EC9B08(&group, (NetGroupIndexContext *)ctx)) return;
    if ((u32)group >= 256) return;
    if (D_00167FB8->groups[entry->f03] && ctx->id != group && id == -1) id = group;
    data[0] = index;
    libc_memset(&q, 0, sizeof(q));
    q.obj = ctx;
    q.f4 = 80;
    q.id = id;
    q.f34 = ctx->f460;
    q.data = data;
    q.sub = 5;
    q.f38 = 1;
    dme_route_message(&q, &res, 0);
}

/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"
typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} NetTransferQueue;
typedef struct {
    u8 f0;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 pad06[2];
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s16 f24;
    s16 f26;
    s32 f28;
    NetTransferQueue queue;
} Ent;
typedef struct {
    u8 pad00[0x404];
    s32 f404;
    s32 f408;
} NetGroupIndexContext;
s32 net_get_host_index(s32 *out, NetGroupIndexContext *group);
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
extern Table *net_object_context;
extern GroupContext *net_stream_context_list;
extern void *libc_memset(void *, s32, u32);

Ent *net_stream_table_get(u32 index);

/* Returns the transfer record at an index. */
Ent *net_stream_record_get(u32 index) {
    return net_stream_table_get(index);
}

/* Tells the group of a stream that the stream is closed: sends its index as message 80,
   sub-message 5. */
void net_stream_send_close(s32 id, u32 index) {
    Req_40 q;
    Res_30 res;
    s32 group;
    u8 data[1];
    Ent *entry;
    GroupContext *ctx;
    if (index >= net_object_context->count) return;
    ctx = net_stream_context_list;
    if (!ctx) return;
    entry = net_stream_record_get(index);
    if (!entry) return;
    if (net_get_host_index(&group, (NetGroupIndexContext *)ctx)) return;
    if ((u32)group >= 256) return;
    if (net_object_context->groups[entry->f03] && ctx->id != group && id == -1) id = group;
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

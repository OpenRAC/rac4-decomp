/* cflags: @ee296 @eeas -O2 -G0 -Wa,-g */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x404];
    u32 id;
    u8 pad408[0x58];
    s32 field460;
} Context;
typedef struct { u8 pad[16]; u32 start, count; } Group;
typedef struct { u8 pad[0x10c]; u32 limit; u8 gap[0x68]; s32 *flags; } Config;
typedef struct { u8 pad[16]; s32 time; } Clock;
typedef struct { u8 gap[8]; s32 len; u8 gap2[4]; void *src; } Queue;
typedef struct {
    u8 state, pad[2], index, close, useId;
    u8 gap[2];
    u32 id;
    u8 gapC[4];
    void *data;
    u8 gap14[12];
    s32 rate;
    u16 pad24, max;
    s32 time;
    Queue q;
} Entry;
typedef struct {
    Context *ctx;
    u8 type;
    u8 pad[3];
    s32 mode;
    u32 id;
    u8 pad10[0x24];
    s32 field34;
    s32 size;
    void *data;
} Message;
extern Context *D_001B7390;
extern Config *net_object_context;
extern Clock *dme_runtime;
extern u8 D_001B7058[];
extern Group *func_01EC8EA8(Context *, u32);
extern s32 func_01EC9B08(u32 *, Context *);
extern Entry *func_01EC9A28(u32);
extern s32 func_01EA71C8(Queue *, u32 *);
extern s32 func_01ECC1C0(void *, u32, u32);
extern void *libc_memset(void *, s32, u32);
extern s32 dme_route_message(Message *, void *, s32);
extern void dme_ring_consume(Queue *, u32);
extern void dme_ring_normalize(Queue *, s32);
extern void *libc_memcpy(void *, void *, u32);
extern void dme_free_slot(void **);
extern void func_01EA6D00(Queue *);
extern void func_01ECC2E8(u32, u32);

/* For each open stream of the local client, sends the next chunk (under 256 bytes) while staying
   within its rate, and frees streams that are closing and empty. */
void func_01ECC498(void) {
    Message msg;
    u8 result[0x30];
    u32 local_index = 256;
    u32 available;
    Context *connection = D_001B7390;
    u32 i;
    Group *group;

    if (!connection || !net_object_context->limit) return;
    group = func_01EC8EA8(connection, connection->id);
    if (!group || group->start >= net_object_context->limit) return;
    if (func_01EC9B08(&local_index, connection) || local_index >= 256) return;
    for (i = 0; i < group->count; i++) {
        u32 stream_id = i + group->start;
        Entry *stream = func_01EC9A28(stream_id);
        u32 destination;
        Queue *queue;
        if (!stream || stream->state != 2) continue;
        destination = stream->id;
        if (net_object_context->flags[stream->index] && connection->id != local_index && stream->useId)
            destination = local_index;
        if (!&stream->q) continue;
        queue = &stream->q;
        available = 0;
        if (func_01EA71C8(queue, &available)) continue;
        if (available) {
            s32 elapsed_time = dme_runtime->time - stream->time;
            u32 size;
            s32 message_size;
            available = stream->max < available ? stream->max : available;
            available = available < 256 ? available : 255;
            size = available;
            if (size * 1000U >= stream->rate * elapsed_time * 1.02) continue;
            message_size = func_01ECC1C0(D_001B7058, stream_id, size);
            libc_memset(&msg, 0, sizeof(msg));
            msg.id = destination;
            msg.type = 0x50;
            msg.field34 = connection->field460;
            msg.mode = 14;
            msg.size = message_size;
            msg.ctx = connection;
            msg.data = D_001B7058;
            if (dme_route_message(&msg, result, 0)) continue;
            stream->time = dme_runtime->time;
            dme_ring_consume(queue, available);
            dme_ring_normalize(queue, 1);
            libc_memcpy(stream->data, stream->q.src, stream->q.len);
        } else if (stream->close) {
            dme_free_slot(&stream->data);
            func_01EA6D00(queue);
            stream->data = NULL;
            stream->state = 1;
            func_01ECC2E8(destination, stream_id);
        }
    }
}

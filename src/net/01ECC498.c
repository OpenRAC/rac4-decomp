/* cflags: @ee296 @eeas -O2 -G0 -Wa,-g */
#include "common.h"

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
extern Config *D_00167F38;
extern Clock *D_00167EFC;
extern u8 D_001B7058[];
extern Group *func_01EC8EA8(Context *, u32);
extern s32 func_01EC9B08(u32 *, Context *);
extern Entry *func_01EC9A28(u32);
extern s32 func_01EA71C8(Queue *, u32 *);
extern s32 func_01ECC1C0(void *, u32, u32);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EA1270(Message *, void *, s32);
extern void func_01EA6D70(Queue *, u32);
extern void func_01EA70B0(Queue *, s32);
extern void *func_0011A370(void *, void *, u32);
extern void func_01EA06A8(void **);
extern void func_01EA6D00(Queue *);
extern void func_01ECC2E8(u32, u32);

void func_01ECC498(void) {
    Message msg;
    u8 result[0x30];
    u32 id = 256;
    u32 available;
    Context *ctx = D_001B7390;
    u32 i;
    Group *group;

    if (!ctx || !D_00167F38->limit) return;
    group = func_01EC8EA8(ctx, ctx->id);
    if (!group || group->start >= D_00167F38->limit) return;
    if (func_01EC9B08(&id, ctx) || id >= 256) return;
    for (i = 0; i < group->count; i++) {
        u32 key = i + group->start;
        Entry *e = func_01EC9A28(key);
        u32 target;
        Queue *q;
        if (!e || e->state != 2) continue;
        target = e->id;
        if (D_00167F38->flags[e->index] && ctx->id != id && e->useId)
            target = id;
        if (!&e->q) continue;
        q = &e->q;
        available = 0;
        if (func_01EA71C8(q, &available)) continue;
        if (available) {
            s32 elapsed = D_00167EFC->time - e->time;
            u32 size;
            s32 bytes;
            available = e->max < available ? e->max : available;
            available = available < 256 ? available : 255;
            size = available;
            if (size * 1000U >= e->rate * elapsed * 1.02) continue;
            bytes = func_01ECC1C0(D_001B7058, key, size);
            func_0011A518(&msg, 0, sizeof(msg));
            msg.id = target;
            msg.type = 0x50;
            msg.field34 = ctx->field460;
            msg.mode = 14;
            msg.size = bytes;
            msg.ctx = ctx;
            msg.data = D_001B7058;
            if (func_01EA1270(&msg, result, 0)) continue;
            e->time = D_00167EFC->time;
            func_01EA6D70(q, available);
            func_01EA70B0(q, 1);
            func_0011A370(e->data, e->q.src, e->q.len);
        } else if (e->close) {
            func_01EA06A8(&e->data);
            func_01EA6D00(q);
            e->data = NULL;
            e->state = 1;
            func_01ECC2E8(target, key);
        }
    }
}

/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct NetContext {
    struct NetContext *next;
    struct NetContext *prev;
    s32 thread_id;
    s32 error;
    s32 f10;
    u8 f14[0x3C];
    s32 buffer;
    s32 buffer_aligned;
    s32 f58;
    s32 f5C;
    s32 f60;
} NetContext;

extern s32 func_00126A90(void);
extern s32 net_rpc_bind(void *, s32, s32, s32);
extern void func_01E9C0B0(void *);
extern void *func_L00_005668D8(s32);
extern void net_free_mp(void *);
extern s32 func_L00_00566950(void);
extern void net_unlock_mp(void);

extern s32 net_context_count[];
extern NetContext *net_context_head[];
extern NetContext *net_context_tail[];

/* Takes the network lock and returns the calling thread's context, creating one with its RPC
   buffer when missing and evicting the oldest past 256. Clears the context error code unless
   keep_error is set; returns 0 on failure. */
NetContext *net_context_get_mp(s32 keep_error) {
    s32 thread_id;
    NetContext *context;
    NetContext *next;
    s32 rpc_buffer;
    u32 mask;

    thread_id = func_00126A90();
    if (func_L00_00566950() < 0) {
        return 0;
    }
    for (context = net_context_head[0]; context != 0; context = context->next) {
        if (thread_id == context->thread_id) {
            goto found;
        }
    }
    net_context_count[0]++;
    if (net_context_count[0] >= 0x100) {
        context = net_context_tail[0];
        next = context->next;
        if (context->prev != 0) {
            context->prev->next = next;
        } else {
            net_context_head[0] = next;
        }
        if (context->next != 0) {
            context->next->prev = context->prev;
        } else {
            net_context_tail[0] = context->prev;
        }
        func_01E9C0B0(context->f14);
        net_free_mp((void *)context->buffer);
        net_free_mp(context);
        net_context_count[0]--;
    }
    context = func_L00_005668D8(0x64);
    if (context == 0) {
        goto found;
    }
    context->thread_id = thread_id;
    context->f58 = 0x800;
    context->f5C = 0x2000;
    context->f60 = 0x20;
    mask = 0xFFFFFFC0;
    rpc_buffer = (s32)func_L00_005668D8(0x87F);
    context->buffer = rpc_buffer;
    if (rpc_buffer != 0) {
        context->buffer_aligned = (rpc_buffer + 0x3F) & ~0x3F;
        if (net_rpc_bind(context->f14, (context->f58 + 0x63) & mask, context->f5C, context->f60) >= 0) {
            goto insert;
        }
        net_free_mp((void *)context->buffer);
    }
    net_free_mp(context);
    net_context_count[0]--;
    net_unlock_mp();
    return 0;
insert:
    context->next = net_context_head[0];
    if (net_context_head[0] != 0) {
        net_context_head[0]->prev = context;
    } else {
        net_context_tail[0] = context;
    }
    net_context_head[0] = context;
    context->prev = 0;
found:
    if (keep_error == 0) {
        context->error = 0;
    }
    return context;
}

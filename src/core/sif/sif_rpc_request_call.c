/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00122780 (NTSC-U func_00122780, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct RpcServer {
    s32 x0, x4, x8, xC, x10, x14, x18, x1C; void *x20; s32 x24, x28, x2C, x30, x34, x38;
    struct RpcServer *x3C;
    struct RpcQueue *x40;
} RpcServer;
typedef struct RpcQueue { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } RpcQueue;
typedef struct { s32 x0, x4, x8, xC, x10; void *x14; s32 x18, x1C, x20, x24, x28, x2C, x30; RpcServer *x34; } RpcCallPacket;
extern void func_00127968(s32);
/* SIF command handler for an RPC call: appends the server to its queue, copies the request's
   parameters into it and wakes the queue's thread if it is idle. */
void sif_rpc_request_call(RpcCallPacket *request) {
    RpcServer *server = request->x34;
    RpcQueue *queue = server->x40;
    if (queue->fC == 0) {
        queue->fC = (s32)server;
    } else {
        ((RpcServer *)queue->f10)->x3C = server;
    }
    queue->f10 = (s32)server;
    server->x20 = request->x14;
    server->x1C = request->x1C;
    server->x24 = request->x20;
    server->xC = request->x24;
    server->x28 = request->x28;
    server->x2C = request->x2C;
    server->x30 = request->x30;
    server->x34 = request->x10;
    if (queue->f0 >= 0 && queue->f4 == 0) {
        func_00127968(queue->f0);
    }
}

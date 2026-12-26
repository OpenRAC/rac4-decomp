/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00122780 (NTSC-U func_00122780, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct RpcServer {
    s32 x0, x4, x8, send_size, x10, x14, x18, client; void *packet_address; s32 function, receive, receive_size, reply_mode, x34, x38;
    struct RpcServer *next;
    struct RpcQueue *queue;
} RpcServer;
typedef struct RpcQueue { s32 thread_id; s32 f4; s32 f8; s32 head; s32 tail; } RpcQueue;
typedef struct { s32 x0, x4, x8, xC, x10; void *packet_address; s32 x18, client, function, send_size, receive, receive_size, reply_mode; RpcServer *server; } RpcCallPacket;
extern void kernel_i_wakeup_thread(s32);
/* SIF command handler for an RPC call: appends the server to its queue, copies the request's
   parameters into it and wakes the queue's thread if it is idle. */
void sif_rpc_request_call(RpcCallPacket *request) {
    RpcServer *server = request->server;
    RpcQueue *queue = server->queue;
    if (queue->head == 0) {
        queue->head = (s32)server;
    } else {
        ((RpcServer *)queue->tail)->next = server;
    }
    queue->tail = (s32)server;
    server->packet_address = request->packet_address;
    server->client = request->client;
    server->function = request->function;
    server->send_size = request->send_size;
    server->receive = request->receive;
    server->receive_size = request->receive_size;
    server->reply_mode = request->reply_mode;
    server->x34 = request->x10;
    if (queue->thread_id >= 0 && queue->f4 == 0) {
        kernel_i_wakeup_thread(queue->thread_id);
    }
}

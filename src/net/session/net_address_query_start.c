/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; } A8;
typedef struct { u8 b[4]; } Buf4;
typedef struct { A8 addr; s32 server_port; s32 f28; s32 retry_timer[2]; s32 attempt_count; s32 keep_alive_enabled; } Sub;
typedef struct { s32 socket; char _p4[0x18]; Sub sub; s32 pending; void *completion_handler; } Obj;
extern void *libc_memset(void *, s32, u32);
extern s32 rt_socket_send_to(s32, A8, s32, Buf4 *, s32, s32 *);
extern s32 net_clock_read(s32 *);
/* Starts a query by sending a 4-byte request to the given address and port, then starts the
   retry timer. Returns 0xD6DA while a query is already running. */
s32 net_address_query_start(Obj *query, A8 addr, s32 port, void *handler) {
    Buf4 buf;
    s32 sent = 0;
    s32 result;
    if (query == 0) {
        return 2;
    }
    if (query->pending != 0) {
        return 0xD6DA;
    }
    if (addr.f0 == 0) {
        return 2;
    }
    if (handler == 0) {
        return 2;
    }
    libc_memset(&query->sub, 0, sizeof(Sub));
    query->sub.f28 = 0;
    query->sub.addr = addr;
    query->sub.server_port = port;
    query->completion_handler = handler;
    buf.b[2] = 0xE4;
    result = rt_socket_send_to(query->socket, query->sub.addr, port, &buf, 4, &sent);
    if (result != 0) {
        return result;
    }
    if (sent != 4) {
        return result;
    }
    net_clock_read(query->sub.retry_timer);
    query->sub.attempt_count++;
    query->pending = 1;
    return 0;
}

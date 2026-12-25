/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void kprintf(char *fmt, ...);
extern s32 func_00156120(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern char D_00195858[];
extern char D_00195890[];

/* Rounds the send and receive sizes up to 64 bytes and issues the RPC command on the client
   shared buffer. Returns -0x21F with a log message when either does not fit. */
s32 net_rpc_call(void *client, s32 command, s32 buffer, s32 send_size, s32 recv_size) {
    s32 send_rounded = (send_size + 0x3F) & ~0x3F;
    s32 recv_rounded = (recv_size + 0x3F) & ~0x3F;
    s32 capacity = *(s32 *)((u8 *)client + 0x30);

    if (capacity < send_rounded || capacity < recv_rounded) {
        kprintf(D_00195858);
        kprintf(D_00195890, command, send_rounded, recv_rounded, capacity);
        return -0x21F;
    }
    return func_00156120(client, command, 0, buffer, send_rounded, buffer, recv_rounded, 0, 0);
}

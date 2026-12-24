/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct Context {
    char _p0[0x14];
    char state[0x40];
    s32 f54;
    s32 maxChunk;
} Context;
typedef struct Socket {
    char _p0[0xC];
    s32 fC;
    s32 flags;
    s32 state;
    char _p18[0x4C];
    s32 timeout;
} Socket;

s32 func_01E9BB70(void *, s32, s32, char *, s32, s32 *, s32);
s32 func_L00_00566950(void);
void func_L00_005669C0(void);
Context *func_L00_005669E0(s32);
s32 func_L00_00566BA0(void *, s32);
Socket *func_L00_00566C80(s32);
s32 func_L00_00566D60(s32);
s32 func_L00_00567650(Context *, Socket *);

/* Receives up to len bytes from a socket in chunks; returns how many came, or -1 with the error set. */
long func_L00_00567910(s32 id, char *buffer, u32 len, s32 flags) {
    Context *context;
    Socket *sock;
    s32 result;
    s32 chunk;
    s32 received = 0;
    s32 status;
    s32 noWait;

    context = func_L00_005669E0(0);
    if (context == NULL) {
        return -1;
    }
    sock = func_L00_00566C80(id);
    if (sock == NULL) {
        return func_L00_00566BA0(context, 9);
    }
    if ((sock->state == 0 || sock->state == 3) && context->maxChunk < len) {
        return func_L00_00566BA0(context, 0x16);
    }
    result = func_L00_00567650(context, sock);
    if (result != 0) {
        return func_L00_00566BA0(context, result);
    }
    noWait = sock->flags & 2;
    status = 0;
    for (;;) {
        if (len == 0) {
            goto out;
        }
        chunk = len;
        if (context->maxChunk < chunk) {
            chunk = context->maxChunk;
        }
        func_L00_005669C0();
        result = func_01E9BB70(context->state, context->f54, sock->fC, buffer, chunk, &status, noWait ? 0 : sock->timeout);
        if (func_L00_00566950() < 0) {
            return func_L00_00566BA0(context, -1);
        }
        if (result < 0) {
            return func_L00_00566BA0(context, func_L00_00566D60(result));
        }
        buffer += result;
        len -= result;
        received += result;
        if (status & 6) {
            goto out;
        }
        if ((flags & 0x40) && (u32)(sock->state - 1) < 2) {
            continue;
        }
        if (result < chunk) {
            goto out;
        }
    }
out:
    if (received == 0 && (noWait || sock->timeout >= 0) && !(status & 4)) {
        return func_L00_00566BA0(context, 0xB);
    }
    func_L00_00566BA0(context, 0);
    return received;
}

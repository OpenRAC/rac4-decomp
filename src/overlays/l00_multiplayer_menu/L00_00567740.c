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
    char _p18[0x50];
    s32 timeout;
} Socket;

s32 func_01E9BC38(void *, s32, s32, char *, s32, s32 *, s32);
s32 func_L00_00566950(void);
void func_L00_005669C0(void);
Context *func_L00_005669E0(s32);
s32 func_L00_00566BA0(void *, s32);
Socket *func_L00_00566C80(s32);
s32 func_L00_00566D60(s32);
s32 func_L00_00567650(Context *, Socket *);

/* Sends len bytes on a socket in chunks no larger than the context's limit; returns how many went, or -1 with the error set. */
long func_L00_00567740(s32 id, char *buffer, u32 len, s32 flags) {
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
    if (flags & 1) {
        status = 2;
    } else {
        status = 0;
    }
    noWait = sock->flags & 2;
    for (;;) {
        if (len == 0) {
            goto out;
        }
        chunk = len;
        if (context->maxChunk < chunk) {
            chunk = context->maxChunk;
        }
        func_L00_005669C0();
        result = func_01E9BC38(context->state, context->f54, sock->fC, buffer, chunk, &status, noWait ? 0 : sock->timeout);
        if (func_L00_00566950() < 0) {
            return func_L00_00566BA0(context, -1);
        }
        if (result < 0) {
            return func_L00_00566BA0(context, func_L00_00566D60(result));
        }
        buffer += result;
        len -= result;
        received += result;
        if (result < chunk) {
            goto out;
        }
    }
out:
    if (received == 0 && (noWait || sock->timeout >= 0)) {
        return func_L00_00566BA0(context, 0xB);
    }
    func_L00_00566BA0(context, 0);
    return received;
}

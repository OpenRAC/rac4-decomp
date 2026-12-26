/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);

typedef struct StreamCursor StreamCursor;
struct StreamCursor {
    u8 *start;
    u8 *end;
    u8 *position;
    s32 fC;
    s32 status;
};

/* Copies n bytes into (mode 1) or out of (mode 2) a context's buffer and advances its position; sets the status and returns 0 on error. */
s32 dme_stream_copy_bytes(s32 mode, StreamCursor *c, u8 *buf, u32 n)
{
    u8 *lim;
    u8 *pos;

    if (mode == 1 && c->status != 0) {
        return 0;
    }
    lim = c->end;
    pos = c->position;
    if (pos >= lim) {
        c->status = 2;
        return 0;
    }
    if (pos == 0) {
        c->status = 2;
        return 0;
    }
    if (buf == 0) {
        c->status = 2;
        return 0;
    }
    if ((u32)(lim - pos) < n) {
        c->status = 8;
        return 0;
    }
    if (mode == 1) {
        libc_memcpy(pos, buf, n);
    } else if (mode == 2) {
        libc_memcpy(buf, pos, n);
    }
    c->position = c->position + n;
    return 1;
}

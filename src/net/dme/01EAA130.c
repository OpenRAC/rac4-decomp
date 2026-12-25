/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void libc_memcpy(u8 *, u8 *, s32);

typedef struct Type1 Type1;
struct Type1 {
    u8 *f0;
    u8 *f4;
    u8 *f8;
    s32 fC;
    s32 f10;
};

/* Copies n bytes into (mode 1) or out of (mode 2) a context's buffer and advances its position; sets the status and returns 0 on error. */
s32 func_01EAA130(s32 mode, Type1 *c, u8 *buf, u32 n)
{
    u8 *lim;
    u8 *pos;

    if (mode == 1 && c->f10 != 0) {
        return 0;
    }
    lim = c->f4;
    pos = c->f8;
    if (pos >= lim) {
        c->f10 = 2;
        return 0;
    }
    if (pos == 0) {
        c->f10 = 2;
        return 0;
    }
    if (buf == 0) {
        c->f10 = 2;
        return 0;
    }
    if ((u32)(lim - pos) < n) {
        c->f10 = 8;
        return 0;
    }
    if (mode == 1) {
        libc_memcpy(pos, buf, n);
    } else if (mode == 2) {
        libc_memcpy(buf, pos, n);
    }
    c->f8 = c->f8 + n;
    return 1;
}

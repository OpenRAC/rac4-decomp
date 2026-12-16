/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Stream Stream;
typedef struct {
    s32 f0;
    s32 (*f4)(Stream *, s32, s32 *, s32);
} StreamVt;
struct Stream {
    StreamVt *vt;
};
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u32 fC;
    u32 f10;
    s32 f14;
    Stream *f18;
} Buf;

extern s32 func_004033B0(s32 value);
extern void func_00403330(s32 a0, s32 a1, s32 a2);
extern void func_00403440(void *buffer);

/* Reallocates the buffer to n + 0x32 bytes keeping its contents, reads once more from the stream
 * unless it hit the end, and returns the data and its length. */
s32 func_0040E938__pal(Buf *b, s32 *outData, u32 *outLen, s32 n)
{
    s32 p;
    s32 got;
    s32 r;

    if (n == 0) {
        return 0;
    }
    b->fC = n + 0x32;
    p = func_004033B0(n + 0x32);
    if (p == 0) {
        return 0x803;
    }
    func_00403330(p, b->f4, b->f10);
    func_00403440((void *)b->f4);
    b->f4 = p;
    if (b->f8 == 0) {
        r = b->f18->vt->f4(b->f18, p + b->f10, &got, b->fC - b->f10);
        if (r != 0) {
            return r;
        }
        b->f10 += got;
        if (b->f10 < b->fC) {
            b->f8 = 1;
        }
    }
    *outData = b->f4;
    b->f14 = 0;
    *outLen = b->f10;
    return 0;
}

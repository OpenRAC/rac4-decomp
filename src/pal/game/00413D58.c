/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x30];
    char *f30;
    char _p34[4];
    u32 f38;
    u32 f3C;
} Buffer;

extern void func_00403330(void *, void *, u32);

s32 func_00413D58__pal(Buffer *buffer, s32 arg1, s32 *written, s32 arg3, void *source, u32 length)
{
    *written = 0;
    if (buffer->f38 + length > buffer->f3C) {
        return 0x20D;
    }
    func_00403330(buffer->f30 + buffer->f38, source, length);
    buffer->f38 += length;
    return 0;
}

/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 bio_write(s32, char *, s32);

typedef struct {
    s32 f0;
    char *f4;
} Type1;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[4];
    s32 f18;
    u8 pad1C[0x20];
    Type1 *f3C;
    s32 f40;
    s32 f44;
} Type2;

/* Processes data and retains the remaining range if progress stops. */
s32 func_L00_004FBC20(Type2 *arg0)
{
    s32 offset = arg0->f44;
    s32 remaining = arg0->f40;
    char *buf = arg0->f3C->f4;
    s32 result;
    do {
        arg0->f18 = 2;
        result = bio_write(arg0->f10, buf + offset, remaining);
        if (result <= 0) {
            arg0->f44 = offset;
            arg0->f40 = remaining;
            return result;
        }
        arg0->f18 = 1;
        if (result == remaining) {
            return offset + result;
        }
        remaining -= result;
        offset += result;
    } while (1);
}

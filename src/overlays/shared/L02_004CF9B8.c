/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad0[0x6C];
    s32 f6C;
    s32 f70;
} Sub4CF9B8;

typedef struct {
    u8 pad0[0xAC];
    Sub4CF9B8 *fAC;
} Arg4CF9B8;

s64 func_L02_004CF9B8(Arg4CF9B8 *arg0) {
    Sub4CF9B8 *sub = arg0->fAC;
    s64 ret = 0;
    s32 t;

    if (sub->f6C > 0) {
        ret = (t = sub->f70 <= 0);
    }
    return ret;
}

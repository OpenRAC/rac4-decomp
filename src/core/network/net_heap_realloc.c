#include "common.h"
#include "names/core.h"

extern s32 libc_mallinfo(s32 arg0);
extern s32 libc_realloc();
s32 D_0021DFC8 = 0;
// Call `libc_realloc`, fill a 0x30-byte local block through `libc_mallinfo`, publish its word 7 to D_0021DFC8, return the first result.
s32 net_heap_realloc(void) {
    s32 buf[0xC];
    s32 r;

    r = libc_realloc();
    libc_mallinfo((s32)buf);
    D_0021DFC8 = buf[7];
    return r;
}

#include "common.h"
#include "names/core.h"

extern void libc_free(s32 arg0);
extern void libc_mallinfo(s32 arg0);

s32 D_0021DFC8 = 0;

// Fill a 0x30-byte state block through the helper and publish its +0x1C word.
void net_heap_free(s32 arg0) {
    s32 buf[0xC];
    libc_free(arg0);
    libc_mallinfo((s32)buf);
    D_0021DFC8 = buf[7];
}

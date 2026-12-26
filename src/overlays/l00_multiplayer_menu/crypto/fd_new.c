#include "common.h"
#include "names/levels.h"

// Clear +0xC, +0x14, +0x1C and +0x20.

typedef struct DescriptorStream {
    char _p0[0xC];
    s32 init;
    char _p10[0x14 - 0x10];
    s32 f14;
    char _p18[0x1C - 0x18];
    s32 handle;
    s32 f20;
} DescriptorStream;

/* Resets a descriptor stream object's init, flags, handle and offset fields and returns 1. */
s32 fd_new(DescriptorStream *bio) {
    bio->init = 0;
    bio->handle = 0;
    bio->f20 = 0;
    bio->f14 = 0;
    return 1;
}

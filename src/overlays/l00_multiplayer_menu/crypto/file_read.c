#include "common.h"
#include "names/core.h"
#include "names/levels.h"

// `libc_fread`(arg1, 1, arg2, +0x20) when +0xC and arg1 are set, else 0.

typedef struct FileStream {
    char _p0[0xC];
    s32 init;
    char _p10[0x20 - 0x10];
    s32 handle;
} FileStream;

extern s32 libc_fread(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Reads up to arg2 bytes into arg1 from the stream's file and returns the count, or 0 if the
   stream is not initialized. */
s32 file_read(FileStream *bio, s32 buffer, s32 length) {
    s32 count = 0;

    if (bio->init != 0 && buffer != 0) {
        count = libc_fread(buffer, 1, length, bio->handle);
    }
    return count;
}

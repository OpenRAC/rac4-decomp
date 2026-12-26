#include "common.h"
#include "names/levels.h"

// Clear +0xC, +0x1C and +0x20.

typedef struct FileStream {
    char _p0[0xC];
    s32 init;
    char _p10[0x1C - 0x10];
    s32 flags;
    s32 handle;
} FileStream;

/* Resets a file stream object's init, flags and handle fields and returns 1. */
s32 file_new(FileStream *bio) {
    bio->init = 0;
    bio->flags = 0;
    bio->handle = 0;
    return 1;
}

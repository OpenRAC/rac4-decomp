/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct FileStream FileStream;
struct FileStream {
    char _p0[0x54];
    s32 reent;
};

s32 libc_vfiprintf_r(s32, void *, s32, s32);

/* Calls the formatter `libc_vfiprintf_r` with the stream's reentrancy pointer, the stream, the format
   and the argument list. */
s32 libc_vfiprintf(FileStream *file, s32 format, s32 args) {
    return libc_vfiprintf_r(file->reent, file, format, args);
}

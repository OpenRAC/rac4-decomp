/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

typedef struct SFile {
    char pad0[0xC];
    u16 flags;
    s16 h;
    char pad10[0x44];
    s32 fd;
} SFile;

extern s32 func_0011C040(s32, s32, s32, s32);
extern s64 libc_write_r(s32, s32, s32, s32);

/* Stream write callback: seeks to the end first for an append stream, marks the recorded offset
   unknown, writes and returns the result. */
s32 libc_swrite(SFile *stream, s32 buffer, s32 size) {
    if (stream->flags & 0x100) {
        func_0011C040(stream->fd, stream->h, 0, 2);
    }
    stream->flags &= 0xEFFF;
    return (s32)libc_write_r(stream->fd, stream->h, buffer, size);
}

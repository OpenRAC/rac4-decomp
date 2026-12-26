/* cflags: -fno-opt-stack */
#include "common.h"

#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct StringStream {
    s8 *write_pointer;
    s32 f4;
    u32 write_space;
    u16 flags;
    s16 fE;
    s8 *buffer_base;
    u32 buffer_size;
    u8 pad18[0x3C];
    s32 reent;
} StringStream;

extern s32 libc_impure_ptr_view[];

u32 libc_vfprintf(StringStream *, s8 *, u8 *);

/* Formats the arguments into the buffer, writing at most size bytes, and returns the length, or
   -1 if it did not fit. */
u32 libc_snprintf(s8 *buffer, u32 size, s8 *format, ...) {
    StringStream stream;
    u8 *args;
    s32 length;

    stream.flags = 0x208;
    stream.write_pointer = buffer;
    stream.buffer_base = buffer;
    stream.reent = libc_impure_ptr_view[0];
    stream.write_space = size;
    stream.buffer_size = size;
    /* first vararg slot: skip the five argument registers saved above it */
    args = (u8 *)__builtin_next_arg(format) - 0x28;
    length = libc_vfprintf(&stream, format, args);
    if (length < size) {
        *stream.write_pointer = 0;
    } else if (size < length) {
        length = -1;
    }
    return length;
}

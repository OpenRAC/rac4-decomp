/* cflags: -fno-opt-stack */
#include "common.h"

#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Type1 {
    s8 *f0;
    s32 f4;
    u32 f8;
    u16 fC;
    s16 fE;
    s8 *f10;
    u32 f14;
    u8 pad18[0x3C];
    s32 f54;
} Type1;

extern s32 libc_impure_ptr_view[];

u32 func_00122A28(Type1 *, s8 *, u8 *);

/* Formats the arguments into the buffer, writing at most size bytes, and returns the length, or
   -1 if it did not fit. */
u32 libc_snprintf(s8 *buffer, u32 size, s8 *format, ...) {
    Type1 stream;
    u8 *args;
    s32 length;

    stream.fC = 0x208;
    stream.f0 = buffer;
    stream.f10 = buffer;
    stream.f54 = libc_impure_ptr_view[0];
    stream.f8 = size;
    stream.f14 = size;
    /* first vararg slot: skip the five argument registers saved above it */
    args = (u8 *)__builtin_next_arg(format) - 0x28;
    length = func_00122A28(&stream, format, args);
    if (length < size) {
        *stream.f0 = 0;
    } else if (size < length) {
        length = -1;
    }
    return length;
}

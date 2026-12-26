#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_vfprintf(void *, s8 *, s8 *);
extern s32 libc_impure_ptr_view[];
#define D_00163E74 (D_00163E74_[0])

/* Formats the arguments into the buffer with no size limit, ends it with zero and returns the
   length. */
s32 libc_sprintf(s8 *buffer, s8 *format, ...) {
    u8 stream[0x58];
    s8 *args;
    s32 length;

    *(s32 *)(stream + 0x8) = 0x7FFFFFFF;
    *(s32 *)(stream + 0x14) = 0x7FFFFFFF;
    *(s16 *)(stream + 0xC) = 0x208;
    *(s32 *)(stream + 0x0) = (s32)buffer;
    *(s32 *)(stream + 0x10) = (s32)buffer;
    *(s32 *)(stream + 0x54) = libc_impure_ptr;
    args = (s8 *)__builtin_next_arg(format) - 0x30;
    length = libc_vfprintf(stream, format, args);
    **(s8 **)stream = 0;
    return length;
}

/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    u8 *p;
    s32 r;
} FILE_;

s32 libc_strlen(u8 *);
u8 *libc_fgets(u8 *, s32, FILE_ *);

/* Reads a line of at most size bytes from the stream's file into buffer and returns its length, or
   0 if nothing was read. */
s32 file_gets(u8 *bio, s8 *buffer, s32 size) {
    s32 length = 0;

    *buffer = 0;
    libc_fgets(buffer, size, *(FILE_ **)(bio + 0x20));
    if (*buffer != 0) {
        length = libc_strlen(buffer);
    }
    return length;
}

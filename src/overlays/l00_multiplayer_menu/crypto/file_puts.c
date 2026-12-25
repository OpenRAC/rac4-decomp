/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern s32 file_write(void *arg0, s32 arg1, s32 arg2);

/* Writes a string to the stream's file and returns the number of bytes written. */
s32 file_puts(void *bio, s8 *text) {
    return file_write(bio, (s32)text, libc_strlen(text));
}

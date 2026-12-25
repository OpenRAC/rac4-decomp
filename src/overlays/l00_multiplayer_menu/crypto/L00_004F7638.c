/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_strlen(s32);
extern s32 bio_socket_write(s32, s32, s32);

/* Writes a zero-terminated string through the BIO socket and returns the write result. */
s32 func_L00_004F7638(s32 bio, s32 text) {
    return bio_socket_write(bio, text, libc_strlen(text));
}

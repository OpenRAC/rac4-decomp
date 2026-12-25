/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 libc_strlen(u8 *text);
extern s32 fd_write(void *stream, s32 buffer, s32 length);

/* Pass the string and its length to the stream's byte writer. */
s32 func_L00_0053CC58(void *stream, u8 *text)
{
    return fd_write(stream, (s32)text, libc_strlen(text));
}

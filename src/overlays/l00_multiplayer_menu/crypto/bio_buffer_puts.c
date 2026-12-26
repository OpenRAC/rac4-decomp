/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *text);
extern s32 bio_write(void *stream, s32 buffer, s32 length);

/* Pass the string and its length to the stream's byte writer. */
s32 bio_buffer_puts(void *stream, u8 *text)
{
    return bio_write(stream, (s32)text, libc_strlen(text));
}

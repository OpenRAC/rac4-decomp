/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_0011AB04(u8 *text);
extern s32 func_L00_0053C410(void *stream, s32 buffer, s32 length);

/* Pass the string and its length to the stream's byte writer. */
s32 func_L00_0053C758(void *stream, u8 *text)
{
    return func_L00_0053C410(stream, (s32)text, func_0011AB04(text));
}

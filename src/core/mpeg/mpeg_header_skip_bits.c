/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void mpeg_skip_bits(void *decoder, s32 command);

/* Skips `command` bits of the video stream; a thin wrapper around the bit skip routine. */
void mpeg_header_skip_bits(void *decoder, s32 count)
{
    mpeg_skip_bits(decoder, count);
}

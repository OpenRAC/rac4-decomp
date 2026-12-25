/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern void func_0013EF40(void *decoder, s32 command);

/* Skips `command` bits of the video stream; a thin wrapper around the bit skip routine. */
void func_00141140(void *decoder, s32 count)
{
    func_0013EF40(decoder, count);
}

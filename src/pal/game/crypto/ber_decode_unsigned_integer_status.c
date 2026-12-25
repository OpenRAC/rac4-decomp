/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 ber_decode_unsigned_integer(void *input, void *output);

s32 codec_error_to_status(s32 error);

/* Runs the unsigned integer decoder and translates its error into a library status code. */
s32 ber_decode_unsigned_integer_status(void *input, void *output)
{
    return codec_error_to_status(ber_decode_unsigned_integer(input, output));
}

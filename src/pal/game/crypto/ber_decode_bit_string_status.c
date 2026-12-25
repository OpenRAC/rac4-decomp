/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 ber_decode_bit_string(void *arg0, void *arg1);

s32 codec_error_to_status(s32 error);

/* Runs the bit string decoder and translates its error into a library status code. */
s32 ber_decode_bit_string_status(void *arg0, void *arg1)
{
    return codec_error_to_status(ber_decode_bit_string(arg0, arg1));
}

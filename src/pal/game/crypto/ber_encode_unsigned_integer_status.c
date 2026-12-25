/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 ber_encode_unsigned_integer(void *arg0, void *arg1, s32 arg2);

s32 codec_error_to_status(s32 error);

/* Runs the unsigned integer encoder and translates its error into a library status code. */
s32 ber_encode_unsigned_integer_status(void *arg0, void *arg1, s32 arg2)
{
    return codec_error_to_status(ber_encode_unsigned_integer(arg0, arg1, arg2));
}

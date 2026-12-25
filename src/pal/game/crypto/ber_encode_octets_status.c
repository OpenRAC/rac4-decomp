/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 func_0040B748(s32 arg0, s32 arg1, s32 arg2, void *arg3);

s32 codec_error_to_status(s32 error);

/* Runs the octet encoder and translates its error into a library status code. */
s32 ber_encode_octets_status(s32 arg0, s32 arg1, s32 arg2, void *arg3)
{
    return codec_error_to_status(func_0040B748(arg0, arg1, arg2, arg3));
}

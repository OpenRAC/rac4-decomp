/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 ber_encode_u16(s32 arg0, s32 arg1, s32 arg2, u16 *arg3);

s32 codec_error_to_status(s32 error);

/* Runs the u16 encoder and translates its error into a library status code. */
s32 ber_encode_u16_status(s32 arg0, s32 arg1, s32 arg2, u16 *arg3)
{
    return codec_error_to_status(ber_encode_u16(arg0, arg1, arg2, arg3));
}

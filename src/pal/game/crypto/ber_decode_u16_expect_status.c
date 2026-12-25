/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 ber_decode_u16_expect(s32 arg0, u16 *arg1);

s32 codec_error_to_status(s32 error);

/* Runs the expected u16 decoder and translates its error into a library status code. */
s32 ber_decode_u16_expect_status(s32 arg0, u16 *arg1)
{
    return codec_error_to_status(ber_decode_u16_expect(arg0, arg1));
}

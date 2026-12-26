/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050D938. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 codec_error_to_status(s32 code);
extern s32 ber_decode_unsigned_integer(void *a0, void *a1);

/* Calls ber_decode_unsigned_integer and converts the codec error into a status code. */
s32 ber_decode_unsigned_integer_status_menu(void *a0, void *a1)
{
    return codec_error_to_status(ber_decode_unsigned_integer(a0, a1));
}

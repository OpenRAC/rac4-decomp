/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 ber_encode_bit_string(s32, u16 *);
extern s32 codec_error_to_status(s32);

/* Calls ber_encode_bit_string and converts the codec error into a status code. */
s32 ber_encode_bit_string_status_menu(s32 cursor, u16 *value)
{
    return codec_error_to_status(ber_encode_bit_string(cursor, value));
}

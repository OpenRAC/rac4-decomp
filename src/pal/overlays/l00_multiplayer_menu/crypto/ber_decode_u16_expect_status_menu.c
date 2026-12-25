/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 ber_decode_u16_expect(s32, u16 *);
extern s32 codec_error_to_status(s32);

/* Calls ber_decode_u16_expect and converts the codec error into a status code. */
s32 ber_decode_u16_expect_status_menu(s32 cursor, u16 *value)
{
    return codec_error_to_status(ber_decode_u16_expect(cursor, value));
}

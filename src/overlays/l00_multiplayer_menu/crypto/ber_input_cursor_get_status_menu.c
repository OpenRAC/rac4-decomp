/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 func_0040B730(s32, u16 *);
extern s32 codec_error_to_status(s32);

/* Calls ber_input_cursor_get and converts the codec error into a status code. */
s32 ber_input_cursor_get_status_menu(s32 cursor, u16 *value)
{
    return codec_error_to_status(func_0040B730(cursor, value));
}

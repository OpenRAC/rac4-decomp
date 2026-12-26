/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050D938. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 codec_error_to_status(s32 code);
extern s32 ber_input_cursor_read_status(void *a0, void *a1);

/* Calls ber_input_cursor_get and converts the codec error into a status code. */
s32 ber_input_cursor_get_status_menu(void *a0, void *a1)
{
    return codec_error_to_status(ber_input_cursor_read_status(a0, a1));
}

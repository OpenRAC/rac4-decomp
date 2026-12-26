/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

// Error codes of the crypto library (0x258, 0x800-0x809) turned into the
// library's own codes, and wrappers that convert the result of each call.

extern s32 ber_input_cursor_read_status(void *source, void *output);

s32 codec_error_to_status(s32 error);

/* Runs the input cursor read and translates its error into a library status code. */
s32 ber_input_cursor_get_status(void *source, void *output)
{
    return codec_error_to_status(ber_input_cursor_read_status(source, output));
}

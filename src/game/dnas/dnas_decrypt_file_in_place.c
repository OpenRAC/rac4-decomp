/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_decrypt_file(s32, u8 *, u32, u8 *);

/* Forwards the request, passing the data pointer twice. */
s32 dnas_decrypt_file_in_place(s32 size, u32 len, u8 *data)
{
    return dnas_decrypt_file(size, data, len, data);
}

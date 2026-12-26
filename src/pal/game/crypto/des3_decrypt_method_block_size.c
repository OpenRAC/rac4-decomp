/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

/* Report the size of this kind of record. */
s32 des3_decrypt_method_block_size(void *object, s32 *size)
{
    *size = 8;
    return 0;
}

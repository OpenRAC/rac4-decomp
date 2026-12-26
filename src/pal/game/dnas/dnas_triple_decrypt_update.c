/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/menu_transfer.h"
#include "names/pal/game.h"

s32 dnas_triple_decrypt_update(Request *request, void *buffer, u32 position, u32 count)
{
    return dnas_decrypt_update(request, buffer, position, count);
}

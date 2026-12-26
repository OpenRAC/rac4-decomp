/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/pal/levels.h"

s32 dnas_update_triple_encrypt(Request *request, void *buffer, u32 position, u32 count)
{
    return dnas_encrypt_blocks(request, buffer, position, count);
}

s32 dnas_update_triple_decrypt_menu(Request *request, void *buffer, u32 position, u32 count)
{
    return dnas_decrypt_blocks_menu(request, buffer, position, count);
}

s32 dnas_update_triple_decrypt_mp(Request *request, void *buffer, u32 position, u32 count)
{
    return dnas_decrypt_blocks_mp(request, buffer, position, count);
}

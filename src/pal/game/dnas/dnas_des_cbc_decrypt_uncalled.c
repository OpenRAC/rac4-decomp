/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/menu_transfer.h"
#include "names/pal/game.h"

extern s32 dnas_init_des_cbc_decrypt(const void *, s32, Request **);

s32 dnas_des_cbc_decrypt_uncalled(void *buffer, const void *argument, u32 position, s32 mode, u32 count)
{
    Request *request;

    if (dnas_init_des_cbc_decrypt(argument, mode, &request) != 0 ||
        dnas_decrypt_update(request, buffer, position, count) != 0) {
        return -1;
    }
    return dnas_finish_decrypt(request) == 0 ? 0 : -1;
}

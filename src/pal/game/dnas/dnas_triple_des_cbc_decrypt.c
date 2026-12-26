/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/menu_transfer.h"
#include "names/pal/game.h"

extern s32 dnas_init_three_key_cbc_decrypt(const void *, s32, s32, s32, Request **);
extern s32 dnas_triple_decrypt_update(Request *, void *, u32, u32);
extern s32 dnas_triple_decrypt_finish(Request *);

s32 dnas_triple_des_cbc_decrypt(void *buffer, const void *argument, s32 a, s32 b, u32 position, s32 mode, u32 count)
{
    Request *request;

    if (dnas_init_three_key_cbc_decrypt(argument, a, b, mode, &request) != 0 ||
        dnas_triple_decrypt_update(request, buffer, position, count) != 0) {
        return -1;
    }
    return dnas_triple_decrypt_finish(request) == 0 ? 0 : -1;
}

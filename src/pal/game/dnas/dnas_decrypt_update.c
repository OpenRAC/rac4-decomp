/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004D1B30. */
#include "common.h"
#include "pal/menu_transfer.h"
#include "names/pal/game.h"

extern s32 alg_decrypt_update_checked(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);

s32 dnas_decrypt_update(Request *request, void *input, u32 position, u32 count)
{
    s32 transferred;
    s32 status;

    do {
        const s32 size = (s32)(count * 8);

        status = alg_decrypt_update_checked(request, (void *)position, &transferred, size, input, size, NULL, 0);
        if (status != 0) {
            break;
        }
        if (transferred != size) {
            status = -2;
        }
    } while (0);
    return status;
}

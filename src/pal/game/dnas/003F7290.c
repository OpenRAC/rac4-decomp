/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/menu_transfer.h"
#include "names/pal/game.h"

extern s32 func_003F6C80__pal(const void *, s32, Request **);

s32 func_003F7290__pal(void *buffer, const void *argument, u32 position, s32 mode, u32 count)
{
    Request *request;

    if (func_003F6C80__pal(argument, mode, &request) != 0 ||
        func_003F7090__pal(request, buffer, position, count) != 0) {
        return -1;
    }
    return dnas_finish_decrypt(request) == 0 ? 0 : -1;
}

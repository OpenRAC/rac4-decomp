/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/menu_transfer.h"

extern s32 func_003F6C80(const void *, s32, Request **);

s32 func_003F7290(void *buffer, const void *argument, u32 position, s32 mode, u32 count)
{
    Request *request;

    if (func_003F6C80(argument, mode, &request) != 0 ||
        func_003F7090(request, buffer, position, count) != 0) {
        return -1;
    }
    return func_003F7118(request) == 0 ? 0 : -1;
}

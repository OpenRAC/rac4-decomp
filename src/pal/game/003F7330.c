/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/menu_transfer.h"

extern s32 func_003F6F00(const void *, s32, s32, s32, Request **);
extern s32 func_003F70F8(Request *, void *, u32, u32);
extern s32 func_003F7160(Request *);

s32 func_003F7330(void *buffer, const void *argument, s32 a, s32 b, u32 position, s32 mode, u32 count)
{
    Request *request;

    if (func_003F6F00(argument, a, b, mode, &request) != 0 ||
        func_003F70F8(request, buffer, position, count) != 0) {
        return -1;
    }
    return func_003F7160(request) == 0 ? 0 : -1;
}

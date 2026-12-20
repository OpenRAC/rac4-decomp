/* cflags: @ee296 -O2 -G0 */
#include "common.h"
/* Donor: src/overlays/l00_multiplayer_menu/L00_0050DBC8.c at 3e23bca0. */

#include "pal/menu_transfer.h"

extern s32 func_L00_0050D7A0(const void *, s32, s32, s32, Request **);
extern s32 func_L00_0050D998(Request *, void *, u32, u32);
extern s32 func_L00_0050DA00(Request *);

s32 func_L00_0050DC58(void *buffer, const void *argument, s32 a, s32 b, u32 position, s32 mode, u32 count) {
    Request *request;

    if (func_L00_0050D7A0(argument, a, b, mode, &request) != 0 ||
        func_L00_0050D998(request, buffer, position, count) != 0) {
        return -1;
    }
    return func_L00_0050DA00(request) == 0 ? 0 : -1;
}

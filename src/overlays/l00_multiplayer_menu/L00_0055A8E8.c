/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* US donor: src/overlays/l00_multiplayer_menu/L00_0050DB28.c (685e3d9f). */
typedef struct Request Request;

extern s32 func_L00_00559DD0(u32 source, u32 options, Request **request);
extern s32 func_L00_0055A058(Request *request, void *buffer, u32 position, u32 count);
extern s32 func_L00_0055A0D0(Request *request);

s32 func_L00_0055A8E8(void *buffer, u32 source, u32 position, u32 options, u32 count) {
    Request *request;
    if (func_L00_00559DD0(source, options, &request) != 0 ||
        func_L00_0055A058(request, buffer, position, count) != 0) {
        return -1;
    }
    return func_L00_0055A0D0(request) == 0 ? 0 : -1;
}

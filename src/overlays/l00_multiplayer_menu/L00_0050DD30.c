/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* US donor: src/overlays/l00_multiplayer_menu/L00_0050DB28.c (685e3d9f). */
typedef struct Request Request;

extern s32 func_L00_0050D520(u32 source, u32 options, Request **request);
extern s32 func_L00_0050D930(Request *request, void *buffer, u32 position, u32 count);
extern s32 func_L00_0050D9B8(Request *request);

s32 func_L00_0050DD30(void *buffer, u32 source, u32 position, u32 options, u32 count) {
    Request *request;
    if (func_L00_0050D520(source, options, &request) != 0 ||
        func_L00_0050D930(request, buffer, position, count) != 0) {
        return -1;
    }
    return func_L00_0050D9B8(request) == 0 ? 0 : -1;
}

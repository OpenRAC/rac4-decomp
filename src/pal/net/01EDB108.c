/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0017FDC8. */
#include "common.h"

extern s32 D_00169CD0;
extern void *D_00169CD4;
extern s32 func_01ED5DD0(s32, s32, s32, void *);
typedef void (*LobbyCallback)(void *, void *);
extern void *D_001BC8B0[124];
extern LobbyCallback D_001BCAA8[124];
extern s32 D_0021DA14;
extern s32 D_0021DA18;

s32 func_01EDB108__pal(u8 *request, LobbyCallback callback, void *context) {
    request[0xC8] = 0;
    if (D_00169CD0 != 1) {
        return -15;
    }
    if (!D_00169CD4) {
        return -16;
    }
    D_0021DA14 = *(s32 *)(request + 0xAC);
    D_001BCAA8[104] = callback;
    D_001BC8B0[104] = context;
    D_0021DA18 = *(s32 *)(request + 0xB0);
    return func_01ED5DD0(1, 0xA7, 0xCC, request) ? -5 : 0;
}

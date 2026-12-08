/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * BYTES 13/144 (12 words differ).
 * The argument temporaries differ and the +0xB0-derived store moves out of the transfer delay
 * slot. The payload is a live 0xCC-byte request. The status globals and request-code bindings
 * still need relocation and interface verification.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01EDB108__pal nonmatching/pal/net/func_01EDB108.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0xAC];
    s32 fAC;
    s32 fB0;
    u8 padB4[0x14];
    u8 fC8;
    u8 padC9[3];
} Request;

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s32 D_001BC9D0;
extern s32 D_001BCBC8;
extern s32 D_0021D994;
extern s32 D_0021D998;
extern s32 func_01ED5DD0(s32, s32, s32, s32);

/* Sends request 0xA7 when the connection permits it. */
s32 func_01EDB108__pal(Request *obj, s32 arg1, s32 arg2)
{
    obj->fC8 = 0;
    if (D_00169CD0 != 1)
        return -15;
    if (D_00169CD4 == 0)
        return -16;
    D_0021D994 = obj->fAC;
    D_0021D998 = obj->fB0;
    D_001BC9D0 = arg2;
    D_001BCBC8 = arg1;
    return func_01ED5DD0(1, 0xA7, 0xCC, (s32)obj) == 0 ? 0 : -5;
}

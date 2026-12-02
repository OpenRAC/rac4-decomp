/* cflags: -fno-schedule-insns2 */
/* PAL SCES_532.85 near miss.
 * BYTES 4/72 (2 words differ). Submits the request and releases the handle. The epilogue restores s0 and ra
 * in the opposite order.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0055ACF8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0055ACF8.c --diff
 */
#include "common.h"

typedef struct Node Node;

extern s32 func_L00_00533118(Node *, void *, s32 *, s32, Node *, s32);
extern void func_003FD538(Node **request);

s32 func_L00_0055ACF8(Node *request)
{
    u8 output[16];
    s32 written;

    s32 status = func_L00_00533118(request, output, &written, 0, NULL, 0);
    func_003FD538(&request);
    return status;
}

/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * BYTES 8/104 (4 words differ).
 * The state and halfword stores and their high halves are scheduled differently around +0x40
 * through +0x4C. The name spans 17 bytes. The request globals and the shutdown callee still
 * need placement and declaration reconciliation.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01ED5D68__pal nonmatching/pal/net/func_01ED5D68.c --diff
 */
#include "common.h"

extern void *func_0011A518(void *, s32, s32);
extern s32 func_01ED94A8(void);
extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s16 D_00169CD8;
extern s8 D_00169CE0[];

/* Clears the service name and shuts down active request state. */
s32 func_01ED5D68__pal(void)
{
    func_0011A518(D_00169CE0, 0, 0x11);
    if (D_00169CD0 != 1) {
        return -15;
    }
    func_01ED94A8();
    D_00169CD0 = 0;
    D_00169CD8 = 0;
    D_00169CD4 = 0;
    return 0;
}

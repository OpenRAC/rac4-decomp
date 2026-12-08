/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * BYTES 1/136 (1 words differ).
 * The branch at +0x44 is likely where retail uses an ordinary branch. The transfer table at
 * PAL 0x001B72D8 uses the canonical initializer name D_1B7258, whose placement and layout
 * still need a shared declaration.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01ECA098__pal nonmatching/pal/net/func_01ECA098.c --diff
 */
#include "net_transfer_record.h"

typedef struct { char _p0[0x100]; u32 f100; } Ctx;
typedef struct { char _p0[0x17C]; s32 *f17C; } Tab;
extern Tab D_1B7258;
extern s32 func_01EC9CB0(s32);

s32 func_01ECA098__pal(void) {
    s32 i;
    for (i = 0; i < ((Ctx *)D_00167F38)->f100; i++) {
        if (D_1B7258.f17C[i] == 0) {
        } else {
            func_01EC9CB0(i);
        }
    }
    return 0;
}

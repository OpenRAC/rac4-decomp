/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern void libc_memset(void *, s32, s32);
extern s32 D_00164740;
extern u8 D_1A9728[];

/* Forgets the module loader binding and clears its stored version. Returns 0. */
s32 sce_lf_reset(void) {
    D_00164740 = -1;
    libc_memset(D_1A9728, 0, 4);
    return 0;
}

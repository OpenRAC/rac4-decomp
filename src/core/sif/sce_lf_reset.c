/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 lf_bind_state;
extern u8 lf_server_version_short[];

/* Forgets the module loader binding and clears its stored version. Returns 0. */
s32 sce_lf_reset(void) {
    lf_bind_state = -1;
    libc_memset(lf_server_version_short, 0, 4);
    return 0;
}

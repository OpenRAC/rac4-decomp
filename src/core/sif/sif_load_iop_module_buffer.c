/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 _sceSifLoadModuleBuffer(s32, s32, s32, s32 *);

/* Calls `_sceSifLoadModuleBuffer` and discards the module result. */
void sif_load_iop_module_buffer(s32 a0, s32 a1, s32 a2) {
    s32 buf[4];
    _sceSifLoadModuleBuffer(a0, a1, a2, buf);
}

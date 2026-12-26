#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void sce_gs_set_def_store_image(void *, s16, s32, s32, s32, s32, s32, s32);
extern void flush_cache(s32);
extern void gs_exec_store_image(void *, s32);
extern void graphics_wait_paths_idle(s32, s32);

/* from rac3-decomp's func_L01_004C5F70 */
void gs_memory_save(s32 dst, s32 src, s32 size) {
    u8 buf[112];
    s32 n = (size + 16383) & ~16383;
    s32 s = 0;
    s32 d = 0;
    while (n > 0) {
        sce_gs_set_def_store_image(buf, (src + s) >> 8, 1, 1, 0, 0, 64, 64);
        s += 16384;
        flush_cache(0);
        gs_exec_store_image(buf, dst + d);
        d += 12288;
        graphics_wait_paths_idle(0, 0);
        n -= 16384;
    }
}

/* Ported from func_L01_00415C18 in OpenRAC rac3-uya-decomp-pal (src/levels/shared/L01_00415A58.c, GPL-3): the rac3 contributors' C, renamed to rac4's symbols. */
/* cflags: -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern s32 sce_gs_set_def_store_image(void *, s32, s32, s32, s32, s32, s32, s32);
extern void flush_cache(s32);
extern s32 gs_exec_store_image(void *, u8 *);
extern s32 vram_depth_buffer_address[];
extern s32 screen_info;
/* from rac2-decomp's func_00285708 */
void depth_buffer_read_rect(s32 x, s32 y, s32 w, s32 h, u8 *dst) {
    u8 image[112];
    sce_gs_set_def_store_image(image, (vram_depth_buffer_address[0] << 8) >> 16, (screen_info << 10) >> 16,
                  0x30, (s16)x, (s16)y, (s16)w, (s16)h);
    flush_cache(0);
    gs_exec_store_image(image, dst);
}

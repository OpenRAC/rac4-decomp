#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 vram_depth_buffer_address[];
extern s32 screen_info[];
extern void sce_gs_set_def_store_image(void *buf, s16 a, s16 b, s32 c, s16 x0, s16 y0, s16 x1, s16 y1);
extern s32 flush_cache(s32);
extern void gs_exec_store_image(void *buf, s32 arg);

void depth_buffer_read_rect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    u8 buf[0x70];

    sce_gs_set_def_store_image(buf, vram_depth_buffer_address[0] >> 8, screen_info[0] >> 6, 0x30, arg0, arg1, arg2, arg3);
    flush_cache(0);
    gs_exec_store_image(buf, arg4);
}

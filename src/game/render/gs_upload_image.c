#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
extern u32 *display_list_cursor;
extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache(s32);
extern int sceGsExecLoadImage(u64 *p1, u64 *p2);
/* Uploads an image to GS memory, with a power-of-two width and height. Appends to the display
   list, or transfers at once when the last argument is nonzero. */
void gs_upload_image(s32 source, s32 dest_block, s32 pixel_format, s32 width_log2, s32 height_log2, s32 immediate) {
    u64 buf[12];
    u32 *p;
    s32 buffer_width = (1 << width_log2) >> 6;
    s32 quadwords = 1 << (width_log2 + height_log2 - 4);
    if (buffer_width <= 0) buffer_width = 1;
    if (immediate == 0) {
        display_list_cursor[0] = 0x10000006;
        display_list_cursor[1] = 0;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = 0x50000006;
        p = display_list_cursor + 4;
        display_list_cursor = display_list_cursor + 28;
    } else {
        p = (u32 *)buf;
    }
    sce_gs_set_def_load_image(p, dest_block, buffer_width, pixel_format, 0, 0, 1 << width_log2, 1 << height_log2);
    if (immediate == 0) {
        display_list_cursor[0] = quadwords | 0x30000000;
        display_list_cursor[1] = source;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = quadwords | 0x50000000;
        display_list_cursor = display_list_cursor + 4;
    } else {
        flush_cache(0);
        sceGsExecLoadImage((u64 *)p, (u64 *)source);
    }
}

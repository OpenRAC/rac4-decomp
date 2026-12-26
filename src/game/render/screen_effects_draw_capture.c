#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void gs_palette_upload_add(s32 arg0, const void *arg1);
extern void screen_effects_add_capture_pass(s32 **pp, s32 *size);

extern s32 screen_buffer_fill_list_size;
extern s32 screen_downsample_list_size;
extern s32 screen_effect_clut_address;
extern s32 D_0020E300[];
extern s32 D_0020E400[];
extern s32 *display_list_cursor;
extern s32 vu1_data_offset;
extern s32 screen_buffer_fill_data_size;
extern s32 screen_downsample_data_size;
extern s32 screen_effect_ramp_clut[];

s32 texture_vram_reserved_size = 0;

/* Appends the display list of a screen effect: a fixed packet, generated vertex data, a palette
   upload and a second fixed packet, advancing the vector unit data offset. */
void screen_effects_draw_capture(void) {
    s32 *data_start;
    s32 data_size;
    s32 end;

    texture_vram_reserved_size = 0x6000;
    display_list_cursor[0] = (screen_buffer_fill_list_size >> 4) | 0x30000000;
    display_list_cursor[1] = (s32)D_0020E300;
    display_list_cursor[2] = vu1_data_offset | 0x03000000;
    display_list_cursor[3] = 0x02000000;
    data_size = 0;
    display_list_cursor += 4;
    data_start = display_list_cursor + 4;
    vu1_data_offset += screen_buffer_fill_data_size;
    screen_effects_add_capture_pass(&data_start, &data_size);
    end = (s32)data_start - 0x10;
    display_list_cursor[0] = ((end - (s32)display_list_cursor) >> 4) | 0x10000000;
    display_list_cursor[2] = vu1_data_offset | 0x03000000;
    display_list_cursor[3] = 0x02000000;
    vu1_data_offset += data_size;
    display_list_cursor = data_start;
    gs_palette_upload_add(screen_effect_clut_address, screen_effect_ramp_clut);
    display_list_cursor[0] = (screen_downsample_list_size >> 4) | 0x30000000;
    display_list_cursor[1] = (s32)D_0020E400;
    display_list_cursor[2] = vu1_data_offset | 0x03000000;
    display_list_cursor[3] = 0x02000000;
    vu1_data_offset += screen_downsample_data_size;
    display_list_cursor += 4;
}

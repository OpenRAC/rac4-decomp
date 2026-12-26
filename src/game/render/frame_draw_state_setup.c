#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern u32 *display_list_cursor;
extern u8 frame_env_gif_packet[];
extern u64 scissor_gif_packet[];
extern u8 frame_draw_state_gif_packet[];
extern s32 view_render_params[];
extern void copy_aligned();
extern void gs_add_register_write(s32, u64, s32);
/* Queues the start-of-frame GS state: two prepared packets, the scissor values, the fog color
   and register 0x51 cleared. */
void frame_draw_state_setup(void) {
    display_list_cursor[0] = 0x30000013;
    display_list_cursor[1] = (u32)frame_draw_state_gif_packet;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000013;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x30000009;
    display_list_cursor[1] = (u32)frame_env_gif_packet;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000009;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x10000003;
    display_list_cursor[1] = 0;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000003;
    scissor_gif_packet[2] = (u64)view_render_params[0x90] | ((u64)view_render_params[0x91] << 16) | ((u64)view_render_params[0x92] << 32) | ((u64)view_render_params[0x93] << 48);
    display_list_cursor += 4;
    scissor_gif_packet[4] = (u64)view_render_params[0x90] | ((u64)view_render_params[0x91] << 16) | ((u64)view_render_params[0x92] << 32) | ((u64)view_render_params[0x93] << 48);
    copy_aligned(display_list_cursor, scissor_gif_packet, 0x30);
    display_list_cursor = (u32 *)((u8 *)display_list_cursor + 0x30);
    gs_add_register_write(0x3D, (u64)view_render_params[0x94] | ((u64)view_render_params[0x95] << 8) | ((u64)view_render_params[0x96] << 16), 0);
    gs_add_register_write(0x51, 0, 0);
}

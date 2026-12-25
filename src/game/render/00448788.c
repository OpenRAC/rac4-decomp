#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern u32 *display_list_cursor;
extern u8 D_001714F0[];
extern u64 D_00171580[];
extern u8 D_001715B0[];
extern s32 view_render_params[];
extern void copy_aligned();
extern void func_004E7990(s32, u64, s32);
/* Queues the start-of-frame GS state: two prepared packets, the scissor values, the fog color
   and register 0x51 cleared. */
void func_00448788(void) {
    display_list_cursor[0] = 0x30000013;
    display_list_cursor[1] = (u32)D_001715B0;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000013;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x30000009;
    display_list_cursor[1] = (u32)D_001714F0;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000009;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x10000003;
    display_list_cursor[1] = 0;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000003;
    D_00171580[2] = (u64)view_render_params[0x90] | ((u64)view_render_params[0x91] << 16) | ((u64)view_render_params[0x92] << 32) | ((u64)view_render_params[0x93] << 48);
    display_list_cursor += 4;
    D_00171580[4] = (u64)view_render_params[0x90] | ((u64)view_render_params[0x91] << 16) | ((u64)view_render_params[0x92] << 32) | ((u64)view_render_params[0x93] << 48);
    copy_aligned(display_list_cursor, D_00171580, 0x30);
    display_list_cursor = (u32 *)((u8 *)display_list_cursor + 0x30);
    func_004E7990(0x3D, (u64)view_render_params[0x94] | ((u64)view_render_params[0x95] << 8) | ((u64)view_render_params[0x96] << 16), 0);
    func_004E7990(0x51, 0, 0);
}

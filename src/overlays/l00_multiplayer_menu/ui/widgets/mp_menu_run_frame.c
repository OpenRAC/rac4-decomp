/* cflags: @divpad -O2 -G8 -fopt-stack */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void mp_menu_draw_frame(void);
extern void func_L00_0061E1B0(void);
extern void memcard_update(void);
extern void memcard_screen_update(void);
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void gs_reset_display_registers(void);
extern s32 snd_dispatch_callbacks(void);
extern void depth_probes_run(void);
extern void vif0_send_chain_once(u8 *);
extern void texture_uploads_frame_begin(s32);
extern void viewport_apply_layout(s32);
extern void frame_draw_state_setup(void);
extern void font_request_texture_refresh(void);
extern void gui_show_page(s32);
extern void func_L00_005AB748(void);
extern void dma_close_draw_section(void);
extern void packet_buffer_send(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_frame_composite(s32);
extern void gfx_put_draw_env(void);
extern void pad_update_all(void);
extern void net_update(void);
extern void usb_keyboard_poll(void);
extern void gui_manager_update_sources_level(void);
extern s32 gui_update(s32);
extern s32 sound_update(void);
extern void mp_lobby_update_requests(s32);

extern u8 D_001170D0[];
extern s32 game_settings[];
extern f32 frame_load_ratio;
extern u8 input_idle_timeout_reached;
extern u64 elapsed_timer_ticks;
s32 mp_menu_run_frame_depth = 0;
u8 mp_menu_wait_net_update_enabled = 0;
extern s32 frame_counter;
extern s32 level_frame_count;
extern s32 mp_session;
extern s32 D_0021DDA0;

/* Runs one frame of the menu: draws a step, times the frame from the timer, syncs and swaps the
   buffers, updates pads and sound. */
void mp_menu_run_frame(void) {
    mp_menu_run_frame_depth++;
    mp_menu_draw_frame();
    func_L00_0061E1B0();
    frame_counter++;
    memcard_update();
    memcard_screen_update();
    packet_wait_flags(1);
    frame_load_ratio = (f32)*(volatile u32 *)0x10000800 / (game_settings[0] != 0 ? 11520.0f : 9600.0f);
    sce_gs_sync_v(0);
    input_idle_timeout_reached = 0;
    level_frame_count++;
    gs_reset_display_registers();
    elapsed_timer_ticks += *(volatile u32 *)0x10000800;
    *(volatile u32 *)0x10000800 = 0;
    D_0021DDA0 = 1;
    snd_dispatch_callbacks();
    depth_probes_run();
    vif0_send_chain_once(D_001170D0);
    texture_uploads_frame_begin(0);
    viewport_apply_layout(0);
    frame_draw_state_setup();
    font_request_texture_refresh();
    gui_show_page(4);
    func_L00_005AB748();
    dma_close_draw_section();
    packet_wait_flags(1);
    packet_buffer_send();
    packet_buffer_swap();
    gfx_queue_second_draw_env();
    gfx_queue_frame_composite(1);
    gfx_put_draw_env();
    pad_update_all();
    if (mp_menu_wait_net_update_enabled) {
        net_update();
    }
    usb_keyboard_poll();
    gui_manager_update_sources_level();
    gui_update(4);
    gui_update(0);
    sound_update();
    if (mp_menu_wait_net_update_enabled && mp_session) {
        mp_lobby_update_requests(mp_session);
    }
    mp_menu_run_frame_depth--;
}

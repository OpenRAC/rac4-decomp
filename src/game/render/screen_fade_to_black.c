/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void dma_buffer_reset(void);
extern void sound_update(void);
extern void gfx_put_draw_env(void);
extern void screen_copy_buffer_draw(s32);
extern void gfx_queue_second_draw_env(void);
extern void gs_add_register_write(s32, u64, s32);
extern void packet_buffer_send(void);
extern void packet_buffer_swap(void);
extern s32 frame_counter;
extern u32 *display_list_cursor;
extern u64 screen_fade_gif_packet[];
extern s32 audio_group_fade_levels[];

/* Fades the screen to black over the given number of frames, then presents one more frame. */
void screen_fade_to_black(s32 frames, s32 fadeSound)
{
    s32 i;
    s32 step;
    s32 j;
    s32 alpha;

    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_counter = frame_counter + 1;
    dma_buffer_reset();
    step = 1024 / frames;
    for (i = frames - 1; i >= 0; i--) {
        if (fadeSound) {
            for (j = 0; j < 6; j++) {
                audio_group_fade_levels[j] = audio_group_fade_levels[j] - step > -1 ? audio_group_fade_levels[j] - step : 0;
            }
            sound_update();
        }
        gfx_put_draw_env();
        screen_copy_buffer_draw(1);
        gfx_queue_second_draw_env();
        gs_add_register_write(0x42, 0x8000000044UL, 0);
        alpha = (i << 7) / (i + 1);
        gs_add_register_write(1, (u64)(0x80 - alpha) << 24, 0);
        display_list_cursor[0] = 0x30000014;
        display_list_cursor[1] = (u32)screen_fade_gif_packet;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = 0x50000014;
        display_list_cursor = display_list_cursor + 4;
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter = frame_counter + 1;
        packet_buffer_send();
        packet_buffer_swap();
    }
    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_counter = frame_counter + 1;
    dma_buffer_reset();
    gfx_put_draw_env();
    screen_copy_buffer_draw(1);
}

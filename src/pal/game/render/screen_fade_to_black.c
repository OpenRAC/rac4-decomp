/* cflags: -mvu0-use-vf0-vf12 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 frame_counter;
extern u32 *display_list_cursor;
extern u64 screen_fade_gif_packet[];
extern s32 audio_group_fade_levels[];
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void dma_buffer_reset(void);
extern void sound_update(void);
extern void gfx_put_draw_env_pal(void);
extern void screen_copy_buffer_draw(s32);
extern void gfx_queue_second_draw_env(void);
extern void gs_add_register_write(s32, u64, s32);
extern void packet_buffer_send(void);
extern void packet_buffer_swap(void);

/* Fades the picture out over a number of frames; with a flag the six sound levels are turned down with it. */
void screen_fade_to_black(s32 count, s32 flag)
{
    s32 step;
    s32 i;
    s32 j;

    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_counter++;
    dma_buffer_reset();
    step = 0x400 / count;
    for (i = count - 1; i >= 0; i--) {
        if (flag != 0) {
            for (j = 0; j < 6; j++) {
                s32 level = audio_group_fade_levels[j] - step;

                audio_group_fade_levels[j] = level < 0 ? 0 : level;
            }
            sound_update();
        }
        gfx_put_draw_env_pal();
        screen_copy_buffer_draw(1);
        gfx_queue_second_draw_env();
        gs_add_register_write(0x42, 0x8000000044, 0);
        gs_add_register_write(1, (u64)(0x80 - (i << 7) / (i + 1)) << 24, 0);
        display_list_cursor[0] = 0x30000014;
        display_list_cursor[1] = (u32)screen_fade_gif_packet;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = 0x50000014;
        display_list_cursor += 4;
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter++;
        if (i == 0) {
            gfx_put_draw_env_pal();
            screen_copy_buffer_draw(1);
        }
        packet_buffer_send();
        packet_buffer_swap();
    }
    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_counter++;
    dma_buffer_reset();
}

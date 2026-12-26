/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_view;
extern void (*split_screen_view_setups[])(void);
extern void (*split_screen_view_overlays[])(void);
extern s32 D_0022249C;
extern s32 split_view_tie_instances[];
extern s32 view_tie_instances_ends[];
extern s32 view_tie_color_buffers[];
extern s32 view_tie_color_slot_lists[];
extern s32 view_tie_color_heads[];
extern s32 view_tie_color_tails[];
extern s32 view_tie_color_sizes[];
extern s32 tie_instances;
extern s32 tie_instances_end;
extern s32 tie_cache_memory;
extern s32 tie_cache_descriptors;
extern s32 tie_cache_head;
extern s32 tie_cache_tail;
extern s32 tie_cache_used_size;
extern s32 game_settings[];
extern f32 frame_time_fraction;
extern f32 view_time_left[2];
extern void hero_update_part_visibility(void);
extern void viewport_apply_layout(s32);
extern void view_draw_frame(s32);
extern void packet_wait_flags(s32);
extern void packet_buffer_send(void);
extern void packet_buffer_swap(void);
extern s32 level_frame_count;
extern void screen_fade_to_black(s32, s32);

/* Draws one split-screen view: sets the player up, copies its frame registers in and out around the draw, and times it. */
void split_screen_draw_view(s32 view, s32 draw_arg, s32 keep_flag, s32 skip_flip)
{
    f32 start_time;
    s32 i;
    s32 j;

    current_view = view;
    hero_update_part_visibility();
    if (split_screen_view_setups[view] != 0) {
        split_screen_view_setups[view]();
    }
    viewport_apply_layout(draw_arg);
    if (keep_flag == 0) {
        D_0022249C = 1;
    }
    i = current_view;
    tie_instances = split_view_tie_instances[i];
    tie_instances_end = view_tie_instances_ends[i];
    tie_cache_memory = view_tie_color_buffers[i];
    tie_cache_descriptors = view_tie_color_slot_lists[i];
    tie_cache_head = view_tie_color_heads[i];
    tie_cache_tail = view_tie_color_tails[i];
    tie_cache_used_size = view_tie_color_sizes[i];
    start_time = (f32)*(volatile u32 *)0x10000800 / (game_settings[0] != 0 ? 11520.0f : 9600.0f);
    view_draw_frame(view);
    view_time_left[view] = frame_time_fraction - start_time;
    j = current_view;
    view_tie_color_heads[j] = tie_cache_head;
    view_tie_color_tails[j] = tie_cache_tail;
    view_tie_color_sizes[j] = tie_cache_used_size;
    if (j != 0) {
        tie_instances = split_view_tie_instances[0];
        tie_instances_end = view_tie_instances_ends[0];
        tie_cache_memory = view_tie_color_buffers[0];
        tie_cache_descriptors = view_tie_color_slot_lists[0];
        tie_cache_head = view_tie_color_heads[0];
        tie_cache_tail = view_tie_color_tails[0];
        tie_cache_used_size = view_tie_color_sizes[0];
    }
    if (skip_flip == 0) {
        if (level_frame_count == 0) {
            screen_fade_to_black(10, 0);
        }
        packet_wait_flags(1);
        packet_buffer_send();
        packet_buffer_swap();
    }
    if (split_screen_view_overlays[view] != 0) {
        split_screen_view_overlays[view]();
    }
}

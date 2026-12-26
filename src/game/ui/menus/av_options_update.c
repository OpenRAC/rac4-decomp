#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern void ui_play_sound(s32 arg0);
extern void ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void ui_message_box_close(s32 index);
extern void av_options_handle_input(void);
extern void display_mode_set(s32 a0);
extern void gui_id_base_clear(s32 *a0);
extern s32 gui_context_current(void);
extern void display_mode_confirm_callback(s32);

extern s8 av_options_mode_confirm_text[];
extern s32 av_options_states[];

s32 av_options_mode_change_delay_frames = 0;
extern s32 av_options_mode_confirm_frames;
u8 display_confirm_countdown_active = 0;
u8 progressive_switch_requested = 0;
extern u8 display_mode_change_pending;

/* Per-frame update of the display and sound page, including the display-mode change: after 15
   frames it switches and asks for confirmation, and reverts when 900 frames pass without an
   answer. */
void av_options_update(s32 *screen) {
    s32 player = gui_context_current();
    s32 *state = (s32 *)((u8 *)av_options_states + player * 0x14);
    s32 frames;

    switch (*state) {
    case 1:
        *state = 0;
        break;
    case 2:
        gui_id_base_clear(screen);
        break;
    case 0:
        av_options_handle_input();
        break;
    }
    if (progressive_switch_requested != 0) {
        av_options_mode_change_delay_frames++;
        if (av_options_mode_change_delay_frames >= 15) {
            display_mode_set(1);
            display_confirm_countdown_active = 1;
            av_options_mode_change_delay_frames = 0;
            av_options_mode_confirm_frames = 0;
            libc_sprintf(av_options_mode_confirm_text, (s8 *)text_get(0x3263), 15);
            ui_message_box_open(gui_context_current(), av_options_mode_confirm_text, display_mode_confirm_callback, 3, 0, 1, 0, -1.0f);
            progressive_switch_requested = 0;
        }
    }
    if (display_confirm_countdown_active != 0) {
        frames = ++av_options_mode_confirm_frames;
        if (frames >= 900) {
            ui_play_sound(4);
            ui_message_box_close(player);
            display_confirm_countdown_active = 0;
            display_mode_set(0);
            display_mode_change_pending = 0;
            return;
        }
        frames = (900 - frames) / 60 + 1;
        libc_sprintf(av_options_mode_confirm_text, (s8 *)text_get(0x3263), frames);
    }
}

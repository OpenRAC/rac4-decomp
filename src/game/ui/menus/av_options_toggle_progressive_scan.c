#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern void ui_play_sound(s32 arg0);
extern void ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void display_mode_set(s32 a0);
extern void av_options_progressive_prompt_callback(s32 arg0);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);
extern s32 progressive_scan;
extern int av_options_progressive_scan_element[];
extern s32 av_options_page;
extern s8 av_options_progressive_prompt_text[];
extern u8 av_options_choice_texts[];

/* When arg0 is set, either opens a prompt built from string 0x50A or resets via `display_mode_set`, then shows the `av_options_choice_texts` slot for `progressive_scan`. */
void av_options_toggle_progressive_scan(s32 arg0) {
    if (arg0 != 0) {
        if (progressive_scan == 0) {
            ui_play_sound(7);
            libc_sprintf(av_options_progressive_prompt_text, (s8 *)text_get(0x50A), 0xF);
            ui_message_box_open(gui_context_current(), (const char *)av_options_progressive_prompt_text, av_options_progressive_prompt_callback, 3, 0, 0, 0, -1.0f);
        } else {
            display_mode_set(0);
            ui_play_sound(0x10);
        }
    }
    gui_element_set_text(ui_id_offset(&av_options_page, av_options_progressive_scan_element[0]), (const char *)(progressive_scan * 0x30 + av_options_choice_texts));
}

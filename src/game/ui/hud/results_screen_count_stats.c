#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct ResultsStatRow {
    s32 shown_value;
    s32 target_value;
    char p8[0x14];
    void (*format)(struct ResultsStatRow *);
    s32 sound;
} ResultsStatRow;

typedef struct {
    s32 step;
    char p4[0x78];
    s32 hold_frames;
    s32 row_index;
    s32 row_count;
    ResultsStatRow rows[6];
    u8 step_started;
} ResultsScreen;

typedef struct {
    s32 f0;
    s32 f4;
} Type3;

extern s32 math_approach_fraction_int(f32, ResultsStatRow *, s32, s32);
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void results_screen_stop_stat_sounds(void);
extern void sound_stop_by_index(s32 arg0, s32 arg1);
extern s32 sound_play_by_index(u32 index, s32 param_a, s32 param_b);
extern void gui_element_set_color(s32, s32);
extern Type3 results_screen_stat_rows[];
extern s32 results_screen_widgets;
extern ResultsScreen results_screen_state[];

/* Counts the current stat row up toward its value with a looping sound, then dims it and moves
   to the next row. */
void results_screen_count_stats(void) {
    ResultsStatRow *row;

    results_screen_state->hold_frames = 1;
    row = &results_screen_state->rows[results_screen_state->row_index];
    if (math_approach_fraction_int(0.1f, row, row->target_value, 1) != 0) {
        if (results_screen_state->step_started == 0) {
            results_screen_state->step_started = 1;
            sound_play_by_index(row->sound, 4, 0);
        }
        gui_element_set_color(ui_id_offset(&results_screen_widgets, results_screen_stat_rows[results_screen_state->row_index].f4), 0x8020F0F0);
        if (row->format != 0) {
            row->format(row);
        }
        return;
    }
    if (results_screen_state->step_started != 0) {
        sound_stop_by_index(row->sound, 0);
    } else {
        ui_play_sound(0x2F);
    }
    gui_element_set_color(ui_id_offset(&results_screen_widgets, results_screen_stat_rows[results_screen_state->row_index].f4), 0x80D0D0D0);
    results_screen_stop_stat_sounds();
    results_screen_state->hold_frames = 10;
    results_screen_state->step_started = 0;
    if (results_screen_state->row_index < results_screen_state->row_count) {
        results_screen_state->row_index++;
    } else {
        results_screen_state->row_index = 0;
        results_screen_state->step++;
    }
}

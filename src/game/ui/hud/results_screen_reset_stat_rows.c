#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct ResultsStatRow {
    s32 shown_value;
    s32 target_value;
    char p8[0x14];
    void (*format)(struct ResultsStatRow *);
    s32 f20;
} ResultsStatRow;

typedef struct {
    char p0[0x80];
    s32 row_index;
    s32 row_count;
    ResultsStatRow rows[6];
} ResultsScreen;

typedef struct {
    s32 f0;
    s32 f4;
} Type3;

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void results_screen_stop_stat_sounds(void);
extern void results_screen_reset_positions(void);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern void gui_element_set_color(s32, s32);
extern Type3 results_screen_stat_rows[];
extern s32 results_screen_widgets;
extern ResultsScreen results_screen_state[];

/* Resets the panel positions and, when there are stat rows, restarts their values and colors. */
void results_screen_reset_stat_rows(void) {
    ResultsScreen *state;
    ResultsStatRow *row;
    s32 i;

    results_screen_reset_positions();
    state = results_screen_state;
    state->row_index = 0;
    gui_element_set_position(ui_id_offset(&results_screen_widgets, 1), 0.5f, 0.5f);
    if (state->row_count != 0) {
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 0xF), 0.5f, 0.5f);
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 7), 0.5f, 0.5f);
        results_screen_stop_stat_sounds();
        for (i = 0; i < 6; i++) {
            row = &state->rows[i];
            row->shown_value = row->target_value;
            if (row->format != 0) {
                row->format(row);
            }
            gui_element_set_color(ui_id_offset(&results_screen_widgets, results_screen_stat_rows[i].f4), 0x80D0D0D0);
        }
        return;
    }
    gui_element_set_position(ui_id_offset(&results_screen_widgets, 7), 0.5f, 0.15f);
}

#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct ResultsStatRow {
    s32 shown_value;
    s32 target_value;
    char text[0x14];
    void (*format)(struct ResultsStatRow *);
    s32 sound;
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

extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_element_set_color(s32 handle, u32 value);

extern Type3 results_screen_stat_rows[];
extern s32 results_screen_widgets_short;
extern ResultsScreen results_screen_state_short;

/* Appends a stat row with its target value, formatter, sound and label to the results screen and
   draws its initial value. */
void results_screen_add_stat_row(s32 value, void (*format)(ResultsStatRow *), s32 sound, s32 label_id) {
    s32 row_index;
    ResultsStatRow *row;

    row_index = results_screen_state_short.row_count;
    results_screen_state_short.row_count = row_index + 1;
    row = &results_screen_state_short.rows[row_index];
    row->target_value = value;
    row->format = format;
    row->sound = sound;
    row->shown_value = 0;
    row->text[0] = 0;
    gui_element_set_visible(ui_id_offset(&results_screen_widgets_short, results_screen_stat_rows[row_index].f4), 1);
    gui_element_set_visible(ui_id_offset(&results_screen_widgets_short, results_screen_stat_rows[row_index].f0), 1);
    gui_element_set_text(ui_id_offset(&results_screen_widgets_short, results_screen_stat_rows[row_index].f0), text_get(label_id));
    gui_element_set_text(ui_id_offset(&results_screen_widgets_short, results_screen_stat_rows[row_index].f4), (u32)results_screen_state_short.rows[row_index].text);
    gui_element_set_color(ui_id_offset(&results_screen_widgets_short, results_screen_stat_rows[row_index].f4), 0x80404040);
    if (row->format != 0) {
        row->format(row);
    }
}

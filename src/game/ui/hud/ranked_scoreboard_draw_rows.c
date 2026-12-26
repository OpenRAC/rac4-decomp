/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 id;
    u8 active;
    u8 pad[3];
    s32 score;
} Player;
typedef struct {
    s32 slot, base, bar, overlay, text;
} Widgets;
typedef struct {
    s32 pad, count, f8, fC, mode;
    u8 pad14[12];
    char texts[4][6];
} RankedScoreboard;
extern RankedScoreboard ranked_scoreboard_state[];
extern Widgets ranked_scoreboard_row_widgets[];
extern s32 ranked_scoreboard_widgets;
extern char ranked_scoreboard_score_format[];
extern s32 ui_ranked_list_get(s32);
extern u32 ui_palette_get_color(s32, s32);
extern s32 ui_id_offset(s32 *, s32);
/* EE ABI: base, target, mode in a0-a2 and interpolation values in f12-f13. */
extern void gui_element_set_fill_fraction(u32, u32, f32, f32, u32);
extern void gui_element_set_corner_colors(s32, u32, u32, u32, u32);
extern s32 ui_ranked_list_get_score_limit(void);
extern void gui_element_set_color(s32, u32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void gui_element_set_size(s32, f32, f32);
extern s32 ui_ranked_list_get_count(void);
extern s32 ui_ranked_list_get_marked_count(void);

/* Draws each row of the ranked scoreboard: player colors, a score bar relative to the target
   score when there is one, the score text and a highlight. */
void ranked_scoreboard_draw_rows(void) {
    s32 i;
    for (i = 0; i < ranked_scoreboard_state[0].count; i++) {
        Player *entry = (Player *)ui_ranked_list_get(i);
        u32 shade_color = ui_palette_get_color(entry->id, 1);
        u32 main_color = ui_palette_get_color(entry->id, 0);
        s32 bar;
        f32 fraction;
        ui_palette_get_color(entry->id, 2);
        gui_element_set_fill_fraction(
                ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].base),
                ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].overlay), 1.0f, 0.0f, 0);
        bar = ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].bar);
        gui_element_set_corner_colors(bar, shade_color, shade_color, main_color, main_color);
        if (ui_ranked_list_get_score_limit()) {
            fraction = (f32)entry->score / (f32)ui_ranked_list_get_score_limit();
            gui_element_set_fill_fraction(
                ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].base),
                ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].bar), fraction, 0.0f, ranked_scoreboard_state[0].mode);
            gui_element_set_color(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].overlay), ui_palette_get_color(entry->id, 2));
        } else {
            gui_element_set_fill_fraction(
                ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].base),
                ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].bar), 1.0f, 0.0f, 0);
        }
        libc_sprintf(ranked_scoreboard_state[0].texts[i], ranked_scoreboard_score_format, entry->score);
        if (!ranked_scoreboard_state[0].mode) {
            if (entry->score >= 1000) {
                if (entry->active)
                    gui_element_set_size(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].text), 0.85f, 0.85f);
                else
                    gui_element_set_size(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].text), 0.75f, 0.75f);
            }
        } else if (entry->active && ui_ranked_list_get_count() != ui_ranked_list_get_marked_count()) {
            goto highlight;
        }
        gui_element_set_color(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].text), 0x80D0D0D0);
        continue;
highlight:
        gui_element_set_color(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].text), 0x8020F0F0);
    }
}

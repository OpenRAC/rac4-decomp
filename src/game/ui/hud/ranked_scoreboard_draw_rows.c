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
} Board;
extern Board ranked_scoreboard_state[];
extern Widgets D_003D92D0[];
extern s32 D_00221728;
extern char D_0021F788[];
extern s32 func_00498DB0(s32);
extern u32 func_00498918(s32, s32);
extern s32 ui_id_offset(s32 *, s32);
/* EE ABI: base, target, mode in a0-a2 and interpolation values in f12-f13. */
extern void gui_element_set_fill_fraction(u32, u32, f32, f32, u32);
extern void gui_element_set_corner_colors(s32, u32, u32, u32, u32);
extern s32 func_00498DD8(void);
extern void gui_element_set_color(s32, u32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void gui_element_set_size(s32, f32, f32);
extern s32 func_00498D70(void);
extern s32 func_00498D80(void);

/* Draws each row of the ranked scoreboard: player colors, a score bar relative to the target
   score when there is one, the score text and a highlight. */
void ranked_scoreboard_draw_rows(void) {
    s32 i;
    for (i = 0; i < ranked_scoreboard_state[0].count; i++) {
        Player *entry = (Player *)func_00498DB0(i);
        u32 shade_color = func_00498918(entry->id, 1);
        u32 main_color = func_00498918(entry->id, 0);
        s32 bar;
        f32 fraction;
        func_00498918(entry->id, 2);
        gui_element_set_fill_fraction(
                ui_id_offset(&D_00221728, D_003D92D0[i].base),
                ui_id_offset(&D_00221728, D_003D92D0[i].overlay), 1.0f, 0.0f, 0);
        bar = ui_id_offset(&D_00221728, D_003D92D0[i].bar);
        gui_element_set_corner_colors(bar, shade_color, shade_color, main_color, main_color);
        if (func_00498DD8()) {
            fraction = (f32)entry->score / (f32)func_00498DD8();
            gui_element_set_fill_fraction(
                ui_id_offset(&D_00221728, D_003D92D0[i].base),
                ui_id_offset(&D_00221728, D_003D92D0[i].bar), fraction, 0.0f, ranked_scoreboard_state[0].mode);
            gui_element_set_color(ui_id_offset(&D_00221728, D_003D92D0[i].overlay), func_00498918(entry->id, 2));
        } else {
            gui_element_set_fill_fraction(
                ui_id_offset(&D_00221728, D_003D92D0[i].base),
                ui_id_offset(&D_00221728, D_003D92D0[i].bar), 1.0f, 0.0f, 0);
        }
        libc_sprintf(ranked_scoreboard_state[0].texts[i], D_0021F788, entry->score);
        if (!ranked_scoreboard_state[0].mode) {
            if (entry->score >= 1000) {
                if (entry->active)
                    gui_element_set_size(ui_id_offset(&D_00221728, D_003D92D0[i].text), 0.85f, 0.85f);
                else
                    gui_element_set_size(ui_id_offset(&D_00221728, D_003D92D0[i].text), 0.75f, 0.75f);
            }
        } else if (entry->active && func_00498D70() != func_00498D80()) {
            goto highlight;
        }
        gui_element_set_color(ui_id_offset(&D_00221728, D_003D92D0[i].text), 0x80D0D0D0);
        continue;
highlight:
        gui_element_set_color(ui_id_offset(&D_00221728, D_003D92D0[i].text), 0x8020F0F0);
    }
}

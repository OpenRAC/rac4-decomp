#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type2 {
    s32 f0;
    s32 f4;
    char p8[0x14];
    void (*f1C)(struct Type2 *);
    s32 f20;
} Type2;

typedef struct {
    char p0[0x80];
    s32 f80;
    s32 f84;
    Type2 f88[6];
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
} Type3;

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void results_screen_stop_stat_sounds(void);
extern void results_screen_reset_positions(void);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern void gui_element_set_color(s32, s32);
extern Type3 D_003D1C48[];
extern s32 D_00221748;
extern Type1 results_screen_state[];

/* Resets the panel positions and, when there are stat rows, restarts their values and colors. */
void func_004B3EF8(void) {
    Type1 *state;
    Type2 *row;
    s32 i;

    results_screen_reset_positions();
    state = results_screen_state;
    state->f80 = 0;
    gui_element_set_position(ui_id_offset(&D_00221748, 1), 0.5f, 0.5f);
    if (state->f84 != 0) {
        gui_element_set_position(ui_id_offset(&D_00221748, 0xF), 0.5f, 0.5f);
        gui_element_set_position(ui_id_offset(&D_00221748, 7), 0.5f, 0.5f);
        results_screen_stop_stat_sounds();
        for (i = 0; i < 6; i++) {
            row = &state->f88[i];
            row->f0 = row->f4;
            if (row->f1C != 0) {
                row->f1C(row);
            }
            gui_element_set_color(ui_id_offset(&D_00221748, D_003D1C48[i].f4), 0x80D0D0D0);
        }
        return;
    }
    gui_element_set_position(ui_id_offset(&D_00221748, 7), 0.5f, 0.15f);
}

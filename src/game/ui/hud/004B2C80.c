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
    s32 f0;
    char p4[0x78];
    s32 f7C;
    s32 f80;
    s32 f84;
    Type2 f88[6];
    u8 f160;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
} Type3;

extern s32 math_approach_fraction_int(f32, Type2 *, s32, s32);
extern void func_00497980(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void results_screen_stop_stat_sounds(void);
extern void sound_stop_by_index(s32 arg0, s32 arg1);
extern s32 func_004E21D8(u32 index, s32 param_a, s32 param_b);
extern void gui_element_set_color(s32, s32);
extern Type3 D_003D1C48[];
extern s32 D_00221748;
extern Type1 results_screen_state[];

/* Counts the current stat row up toward its value with a looping sound, then dims it and moves
   to the next row. */
void func_004B2C80(void) {
    Type2 *row;

    results_screen_state->f7C = 1;
    row = &results_screen_state->f88[results_screen_state->f80];
    if (math_approach_fraction_int(0.1f, row, row->f4, 1) != 0) {
        if (results_screen_state->f160 == 0) {
            results_screen_state->f160 = 1;
            func_004E21D8(row->f20, 4, 0);
        }
        gui_element_set_color(ui_id_offset(&D_00221748, D_003D1C48[results_screen_state->f80].f4), 0x8020F0F0);
        if (row->f1C != 0) {
            row->f1C(row);
        }
        return;
    }
    if (results_screen_state->f160 != 0) {
        sound_stop_by_index(row->f20, 0);
    } else {
        func_00497980(0x2F);
    }
    gui_element_set_color(ui_id_offset(&D_00221748, D_003D1C48[results_screen_state->f80].f4), 0x80D0D0D0);
    results_screen_stop_stat_sounds();
    results_screen_state->f7C = 10;
    results_screen_state->f160 = 0;
    if (results_screen_state->f80 < results_screen_state->f84) {
        results_screen_state->f80++;
    } else {
        results_screen_state->f80 = 0;
        results_screen_state->f0++;
    }
}

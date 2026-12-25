#include "common.h"
#include "names/game.h"

typedef struct Type2 {
    s32 f0;
    s32 f4;
    char f8[0x14];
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

extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_element_set_color(s32 handle, u32 value);

extern Type3 D_003D1C48[];
extern s32 D_221748;
extern Type1 D_3096A8;

/* Appends a stat row with its target value, formatter, sound and label to the results screen and
   draws its initial value. */
void results_screen_add_stat_row(s32 value, void (*format)(Type2 *), s32 sound, s32 label_id) {
    s32 row_index;
    Type2 *row;

    row_index = D_3096A8.f84;
    D_3096A8.f84 = row_index + 1;
    row = &D_3096A8.f88[row_index];
    row->f4 = value;
    row->f1C = format;
    row->f20 = sound;
    row->f0 = 0;
    row->f8[0] = 0;
    gui_element_set_visible(ui_id_offset(&D_221748, D_003D1C48[row_index].f4), 1);
    gui_element_set_visible(ui_id_offset(&D_221748, D_003D1C48[row_index].f0), 1);
    gui_element_set_text(ui_id_offset(&D_221748, D_003D1C48[row_index].f0), text_get(label_id));
    gui_element_set_text(ui_id_offset(&D_221748, D_003D1C48[row_index].f4), (u32)D_3096A8.f88[row_index].f8);
    gui_element_set_color(ui_id_offset(&D_221748, D_003D1C48[row_index].f4), 0x80404040);
    if (row->f1C != 0) {
        row->f1C(row);
    }
}

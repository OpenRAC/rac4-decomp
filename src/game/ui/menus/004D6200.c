#include "common.h"
#include "names/game.h"

typedef struct Type2 {
    s32 f0;
    s32 f4;
} Type2;

typedef struct Type3 {
    char _p0[0x54];
    s32 f54;
} Type3;

typedef struct Type1 {
    s32 f0;
    s32 f4;
    Type2 *f8;
} Type1;

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_color(s32, s32);

/* Row callback of the results list: sets the label and value of the row and highlights it when
   selected. */
void func_004D6200(Type3 *list, Type1 *row, s32 index) {
    s32 *group;
    Type2 *entry;

    group = &row->f4;
    entry = row->f8;
    gui_element_set_text(ui_id_offset(group, 2), entry->f0);
    gui_element_set_text(ui_id_offset(group, 3), entry->f4);
    if (index == list->f54) {
        gui_element_set_color(ui_id_offset(group, 2), 0x80D0D0D0);
        gui_element_set_color(ui_id_offset(group, 3), 0x80D0D0D0);
        return;
    }
    gui_element_set_color(ui_id_offset(group, 2), 0x80808080);
    gui_element_set_color(ui_id_offset(group, 3), 0x80808080);
}

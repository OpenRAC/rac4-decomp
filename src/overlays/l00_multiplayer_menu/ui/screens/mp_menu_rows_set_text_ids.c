#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Widget Widget;
typedef struct RowWidgetVtable {
    u8 pad0[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 pad24[0x28 - 0x24];
    void (*set_label)(Widget *, char *);
    u8 pad2C[0xE8 - 0x2C];
    void (*set_text)(Widget *, char *);
} RowWidgetVtable;
struct Widget {
    u8 pad0[0x58];
    RowWidgetVtable *vt;
};

typedef struct MpRowMenu {
    u8 pad0[0xB0];
    Widget *widgets[100];
    s32 gui_id_base;
} MpRowMenu;

extern char *text_get(s32);
extern void mp_widget_set_fitted_text_primary(char *, s32, s32, Widget *, f32);
extern char mp_menu_empty_text[];

static __inline__ void put(MpRowMenu *self, s32 *rows, s32 i, char *text, s32 color, f32 scale, char **notes, s32 idx) {
    mp_widget_set_fitted_text_primary(text, 0, color, self->widgets[rows[i]], scale);
    if (notes != 0) {
        self->widgets[rows[i]]->vt->set_text(self->widgets[rows[i]], notes[idx]);
    } else {
        self->widgets[rows[i]]->vt->set_text(self->widgets[rows[i]], mp_menu_empty_text);
    }
}

static __inline__ s32 entry_id(MpRowMenu *self, s32 n) { return self->gui_id_base | n; }
/* Sets ten menu rows (slots of the large font if alt, else of the small one) to the entries first..first+9
 * of a list of text numbers, with a second column of strings when there is one, and blanks the rest. */
void mp_menu_rows_set_text_ids(MpRowMenu *const menu, s32 alt, s32 first, s32 *texts, char **values, s32 count) {
    s32 rowsA[10] = { 12, 13, 14, 15, 16, 17, 18, 19, 20, 21 };
    s32 rowsB[10] = { 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 };
    s32 flagsA[10] = { 37, 36, 35, 34, 33, 32, 31, 30, 29, 28 };
    s32 flagsB[10] = { 18, 17, 16, 15, 14, 13, 12, 11, 10, 9 };
    s32 *rows;
    s32 *flags;
    s32 i;

    rows = rowsB;
    if (alt != 0) {
        rows = rowsA;
    }
    flags = flagsB;
    if (alt != 0) {
        flags = flagsA;
    }
    for (i = 0; i < 10; i++) {
        s32 idx = i + first;

        if (idx < count) {
            if (texts != 0) {
                put(menu, rows, i, text_get(texts[idx]), entry_id(menu, flags[i]), alt ? 1.0f : 0.8f, values, idx);
                menu->widgets[rows[i]]->vt->set_state(menu->widgets[rows[i]], 4, 0);
            } else {
                menu->widgets[rows[i]]->vt->set_label(menu->widgets[rows[i]], mp_menu_empty_text);
                menu->widgets[rows[i]]->vt->set_text(menu->widgets[rows[i]], mp_menu_empty_text);
                menu->widgets[rows[i]]->vt->set_state(menu->widgets[rows[i]], 1, 0);
            }
        } else {
            menu->widgets[rows[i]]->vt->set_label(menu->widgets[rows[i]], mp_menu_empty_text);
            menu->widgets[rows[i]]->vt->set_text(menu->widgets[rows[i]], mp_menu_empty_text);
            menu->widgets[rows[i]]->vt->set_state(menu->widgets[rows[i]], 1, 0);
        }
    }
}

#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Widget Widget;
typedef struct WidgetVtbl {
    u8 pad0[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 pad24[0x28 - 0x24];
    void (*set_label)(Widget *, char *);
    u8 pad2C[0xE8 - 0x2C];
    void (*set_text)(Widget *, char *);
} WidgetVtbl;
struct Widget {
    u8 pad0[0x58];
    WidgetVtbl *vt;
};

typedef struct LadderScreen {
    u8 pad0[0xB0];
    Widget *widgets[96];
} LadderScreen;

extern s32 mp_ladder_category_entry_count(u32);
extern s32 mp_ladder_entry_name(u32, s32);
extern char mp_menu_empty_text[];

/* Set ten menu rows (slots 12-21 if alt, else 22-31) to list entries first..first+9 (mode 4), blanking the rest (mode 1). */
void mp_ladder_screen_fill_rows(LadderScreen *self, s32 alt, s32 first, s32 list) {
    s32 rowsA[10] = { 12, 13, 14, 15, 16, 17, 18, 19, 20, 21 };
    s32 rowsB[10] = { 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 };
    s32 *rows;
    s32 i;

    rows = rowsB;
    if (alt != 0) {
        rows = rowsA;
    }
    for (i = 0; i < 10; i++) {
        s32 idx = i + first;

        if (idx < mp_ladder_category_entry_count(list)) {
            char *name = (char *)mp_ladder_entry_name(list, idx);

            self->widgets[rows[i]]->vt->set_label(self->widgets[rows[i]], name ? name : mp_menu_empty_text);
            self->widgets[rows[i]]->vt->set_text(self->widgets[rows[i]], mp_menu_empty_text);
            self->widgets[rows[i]]->vt->set_state(self->widgets[rows[i]], 4, 0);
        } else {
            self->widgets[rows[i]]->vt->set_label(self->widgets[rows[i]], mp_menu_empty_text);
            self->widgets[rows[i]]->vt->set_text(self->widgets[rows[i]], mp_menu_empty_text);
            self->widgets[rows[i]]->vt->set_state(self->widgets[rows[i]], 1, 0);
        }
    }
}

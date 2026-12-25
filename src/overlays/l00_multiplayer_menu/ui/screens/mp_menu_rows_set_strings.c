#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Widget Widget;
typedef struct WidgetVt {
    u8 pad0[0x20];
    void (*x20)(Widget *, s32, s32);
    u8 pad24[0x28 - 0x24];
    void (*x28)(Widget *, char *);
    u8 pad2C[0xE8 - 0x2C];
    void (*xE8)(Widget *, char *);
} WidgetVt;
struct Widget {
    u8 pad0[0x58];
    WidgetVt *vt;
};

typedef struct Menu {
    u8 pad0[0xB0];
    Widget *xB0[100];
    s32 x240;
} Menu;

extern void func_L00_00764E68(char *, s32, s32, Widget *, f32);
extern char mp_menu_empty_text[];

static __inline__ void put(Menu *self, s32 *rows, s32 i, char *text, s32 color, f32 scale, char **notes, s32 idx) {
    func_L00_00764E68(text, 0, color, self->xB0[rows[i]], scale);
    if (notes != 0) {
        self->xB0[rows[i]]->vt->xE8(self->xB0[rows[i]], notes[idx]);
    } else {
        self->xB0[rows[i]]->vt->xE8(self->xB0[rows[i]], mp_menu_empty_text);
    }
}

static __inline__ s32 entry_id(Menu *self, s32 flag) { return self->x240 | flag; }

/* Sets ten menu rows (slots of the large font if alt, else of the small one) to the entries first..first+9
 * of a list of strings, with a second column of strings when there is one, and blanks the rest. */
void mp_menu_rows_set_strings(Menu *const menu, s32 alt, s32 first, char **labels, char **values, s32 count) {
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
            if (labels != 0) {
                put(menu, rows, i, labels[idx], entry_id(menu, flags[i]), alt ? 1.0f : 0.8f, values, idx);
                menu->xB0[rows[i]]->vt->x20(menu->xB0[rows[i]], 4, 0);
            } else {
                menu->xB0[rows[i]]->vt->x28(menu->xB0[rows[i]], mp_menu_empty_text);
                menu->xB0[rows[i]]->vt->xE8(menu->xB0[rows[i]], mp_menu_empty_text);
                menu->xB0[rows[i]]->vt->x20(menu->xB0[rows[i]], 1, 0);
            }
        } else {
            menu->xB0[rows[i]]->vt->x28(menu->xB0[rows[i]], mp_menu_empty_text);
            menu->xB0[rows[i]]->vt->xE8(menu->xB0[rows[i]], mp_menu_empty_text);
            menu->xB0[rows[i]]->vt->x20(menu->xB0[rows[i]], 1, 0);
        }
    }
}

/* Not matching yet: BYTES 84/1060 (tools/try_func.py func_L00_00761588 --diff). Not part of the build. */
#include "common.h"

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
    s32 f240;
} Menu;

extern void func_L00_00764E68(s32, s32, s32, Widget *, f32);
extern char D_002216A0[];

static inline s32 item_color(Menu *self, s32 color) {
    return self->f240 | color;
}

static inline void set_entry(Menu *self, s32 *row, s32 value, s32 color, f32 scale, char **names, s32 idx) {
    func_L00_00764E68(value, 0, color, self->xB0[*row], scale);
    if (names != 0) {
        self->xB0[*row]->vt->xE8(self->xB0[*row], names[idx]);
    } else {
        self->xB0[*row]->vt->xE8(self->xB0[*row], D_002216A0);
    }
}

void func_L00_00761588(Menu *self, s32 alt, s32 first, s32 *values, char **names, s32 count) {
    s32 rowsA[10] = { 12, 13, 14, 15, 16, 17, 18, 19, 20, 21 };
    s32 rowsB[10] = { 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 };
    s32 colsA[10] = { 37, 36, 35, 34, 33, 32, 31, 30, 29, 28 };
    s32 colsB[10] = { 18, 17, 16, 15, 14, 13, 12, 11, 10, 9 };
    s32 *rows;
    s32 *cols;
    s32 i;

    rows = rowsB;
    if (alt != 0) {
        rows = rowsA;
    }
    cols = colsB;
    if (alt != 0) {
        cols = colsA;
    }
    for (i = 0; i < 10; i++) {
        s32 idx = i + first;

        if (idx < count) {
            if (values != 0) {
                set_entry(self, &rows[i], values[idx], item_color(self, cols[i]), alt != 0 ? 1.0f : 0.8f, names, idx);
                self->xB0[rows[i]]->vt->x20(self->xB0[rows[i]], 4, 0);
            } else {
                self->xB0[rows[i]]->vt->x28(self->xB0[rows[i]], D_002216A0);
                self->xB0[rows[i]]->vt->xE8(self->xB0[rows[i]], D_002216A0);
                self->xB0[rows[i]]->vt->x20(self->xB0[rows[i]], 1, 0);
            }
        } else {
            self->xB0[rows[i]]->vt->x28(self->xB0[rows[i]], D_002216A0);
            self->xB0[rows[i]]->vt->xE8(self->xB0[rows[i]], D_002216A0);
            self->xB0[rows[i]]->vt->x20(self->xB0[rows[i]], 1, 0);
        }
    }
}

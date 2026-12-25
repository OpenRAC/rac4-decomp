#include "common.h"
#include "names/pal/level_00.h"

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
    Widget *xB0[96];
} Menu;

extern s32 func_L00_0077FB48(u32);
extern s32 func_L00_0077A790(u32, s32);
extern char mp_menu_empty_text[];

/* Set ten menu rows (slots 12-21 if alt, else 22-31) to list entries first..first+9 (mode 4), blanking the rest (mode 1). */
void func_L00_00766DF0(Menu *self, s32 alt, s32 first, s32 list) {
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

        if (idx < func_L00_0077FB48(list)) {
            char *name = (char *)func_L00_0077A790(list, idx);

            self->xB0[rows[i]]->vt->x28(self->xB0[rows[i]], name ? name : mp_menu_empty_text);
            self->xB0[rows[i]]->vt->xE8(self->xB0[rows[i]], mp_menu_empty_text);
            self->xB0[rows[i]]->vt->x20(self->xB0[rows[i]], 4, 0);
        } else {
            self->xB0[rows[i]]->vt->x28(self->xB0[rows[i]], mp_menu_empty_text);
            self->xB0[rows[i]]->vt->xE8(self->xB0[rows[i]], mp_menu_empty_text);
            self->xB0[rows[i]]->vt->x20(self->xB0[rows[i]], 1, 0);
        }
    }
}

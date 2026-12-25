#include "common.h"
#include "names/game.h"

typedef struct Widget Widget;

typedef struct WidgetVtbl {
    u8 pad0[0xE8];
    void (*setText)(Widget *, const char *);
} WidgetVtbl;

struct Widget {
    u8 pad0[0x58];
    WidgetVtbl *vt;
};

typedef struct Menu_0074BF80 {
    u8 pad0[0xB0];
    Widget *widgets[109];
    s32 ids[4];
    s32 sel[4];
    u8 pad284[0x10];
    u8 ready[4];
} Menu_0074BF80;


extern s32 *func_L00_00764668(void);
extern const char *text_get(s32 id);

// Fills the three labels of each of the four player rows: the chosen entry's name, a "ready" mark
// and a marker for every row but the first; an empty row shows blanks and an empty-slot text.
void func_L00_007473D0(Menu_0074BF80 *self) {
    s32 nameIds[4] = { 7, 8, 9, 10 };
    s32 readyIds[4] = { 11, 12, 13, 14 };
    s32 markIds[4] = { 19, 20, 21, 22 };
    s32 *names;
    s32 i;

    names = func_L00_00764668();
    for (i = 0; i < 4; i++) {
        if (~self->ids[i] != 0) {
            self->widgets[nameIds[i]]->vt->setText(self->widgets[nameIds[i]], (const char *)names[self->sel[i]]);
            self->widgets[readyIds[i]]->vt->setText(self->widgets[readyIds[i]], self->ready[i] ? text_get(0x1633) : "");
            self->widgets[markIds[i]]->vt->setText(self->widgets[markIds[i]], i ? text_get(0x177) : "");
        } else {
            self->widgets[nameIds[i]]->vt->setText(self->widgets[nameIds[i]], "");
            self->widgets[readyIds[i]]->vt->setText(self->widgets[readyIds[i]], text_get(0x344A));
            self->widgets[markIds[i]]->vt->setText(self->widgets[markIds[i]], "");
        }
    }
}

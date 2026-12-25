#include "common.h"
#include "names/pal/levels.h"

typedef struct Widget Widget;
typedef struct Menu Menu;
typedef struct WidgetVt {
    u8 pad0[0x20];
    s32 (*x20)(Widget *, s32, s32);
} WidgetVt;
struct Widget {
    u8 pad0[0xC];
    Menu *xC;
    u8 pad10[0x58 - 0x10];
    WidgetVt *vt;
};

typedef struct Item {
    s32 type;
} Item;

typedef struct Desc {
    u8 pad0[0x44];
    s32 x44;
    Item *x48[1];
} Desc;

struct Menu {
    u8 pad0[0xAC];
    s32 xAC;
    Widget *xB0[(0x244 - 0xB0) / 4];
    u8 *x244;
    s32 x248;
    u8 *x24C;
};

extern void *func_0015DB90(u32, void *);
extern Widget *mp_widget_construct(void *, Desc *);
extern Widget *func_L00_00714AD8(void *, Desc *);
extern Widget *func_L00_00714EC8(void *, Desc *);
extern Widget *func_L00_00715438(void *, Desc *);
extern Widget *func_L00_00715ED8(void *, Desc *);
extern Widget *func_L00_00715D48(void *, Desc *);
extern Widget *func_L00_007163D8(void *, Desc *);
extern Widget *func_L00_00717260(void *, Desc *);
extern Widget *func_L00_007181D0(void *, Desc *);
extern Widget *func_L00_007170C0(void *, Desc *);
extern Widget *func_L00_00718850(void *, Desc *);
extern Widget *func_L00_00718C48(void *, Desc *);
extern Widget *func_L00_0071A670(void *, Desc *);
extern Widget *func_L00_00719558(void *, Desc *);
extern s32 func_L00_0071F5D0(Menu *);
extern void func_L00_0071F750(Menu *, s32, s32);

/* Creates one widget per descriptor in the screen's memory block, choosing the widget class from
   the descriptor type, then selects the first selectable one. */
void func_L00_0071EE50(Menu *screen, Desc *desc) {
    u8 *cursor;
    void *p;
    Widget *w;
    s32 i;

    cursor = screen->x24C;
    screen->xAC = desc->x44;
    for (i = 0; i < screen->xAC; i++) {
        if (desc->x48[i]->type == -1) {
            p = func_0015DB90(0x5C, cursor);
            cursor += 0x5C;
            w = mp_widget_construct(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 0) {
            p = func_0015DB90(0x60, cursor);
            cursor += 0x60;
            w = func_L00_00714AD8(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 1) {
            p = func_0015DB90(0x74, cursor);
            cursor += 0x74;
            w = func_L00_00714EC8(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 2) {
            p = func_0015DB90(0x14B0, cursor);
            cursor += 0x14B0;
            w = func_L00_00715438(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 4) {
            p = func_0015DB90(0x80, cursor);
            cursor += 0x80;
            w = func_L00_00715ED8(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (desc->x48[i]->type == 3) {
            p = func_0015DB90(0x7C, cursor);
            cursor += 0x7C;
            w = func_L00_00715D48(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (desc->x48[i]->type == 5) {
            p = func_0015DB90(0x534, cursor);
            cursor += 0x534;
            w = func_L00_007163D8(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 7) {
            p = func_0015DB90(0x10E98, cursor);
            w = func_L00_00717260(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
            cursor += 0x10E98;
        } else if (desc->x48[i]->type == 8) {
            p = func_0015DB90(0xAC, cursor);
            cursor += 0xAC;
            w = func_L00_007181D0(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 6) {
            p = func_0015DB90(0x60, cursor);
            cursor += 0x60;
            w = func_L00_007170C0(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (desc->x48[i]->type == 9) {
            p = func_0015DB90(0x80, cursor);
            cursor += 0x80;
            w = func_L00_00718850(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 10) {
            p = func_0015DB90(0x138, cursor);
            cursor += 0x138;
            w = func_L00_00718C48(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (desc->x48[i]->type == 11) {
            p = func_0015DB90(0x4A0, cursor);
            cursor += 0x4A0;
            w = func_L00_0071A670(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 12) {
            p = func_0015DB90(0xF84, cursor);
            cursor += 0xF84;
            w = func_L00_00719558(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        }
        screen->xB0[i]->xC = screen;
    }
    screen->x244 = cursor;
    screen->x248 = cursor - screen->x24C;
    func_L00_0071F750(screen, func_L00_0071F5D0(screen), 0);
}

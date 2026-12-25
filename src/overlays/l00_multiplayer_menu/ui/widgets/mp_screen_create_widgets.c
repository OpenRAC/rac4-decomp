#include "common.h"
#include "names/levels.h"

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

extern void *func_0015DB80(u32, void *);
extern Widget *mp_widget_construct(void *, Desc *);
extern Widget *func_L00_00710CB8(void *, Desc *);
extern Widget *func_L00_007110A8(void *, Desc *);
extern Widget *func_L00_00711618(void *, Desc *);
extern Widget *func_L00_007120B8(void *, Desc *);
extern Widget *func_L00_00711F28(void *, Desc *);
extern Widget *func_L00_007125B8(void *, Desc *);
extern Widget *func_L00_00713440(void *, Desc *);
extern Widget *func_L00_00714388(void *, Desc *);
extern Widget *func_L00_007132A0(void *, Desc *);
extern Widget *func_L00_00714A08(void *, Desc *);
extern Widget *func_L00_00714E00(void *, Desc *);
extern Widget *func_L00_00716828(void *, Desc *);
extern Widget *func_L00_00715710(void *, Desc *);
extern s32 mp_screen_first_selectable(Menu *);
extern void mp_screen_set_selection(Menu *, s32, s32);

/* Creates one widget per descriptor in the screen's memory block, choosing the widget class from
   the descriptor type, then selects the first selectable one. */
void mp_screen_create_widgets(Menu *screen, Desc *desc) {
    u8 *cursor;
    void *p;
    Widget *w;
    s32 i;

    cursor = screen->x24C;
    screen->xAC = desc->x44;
    for (i = 0; i < screen->xAC; i++) {
        if (desc->x48[i]->type == -1) {
            p = func_0015DB80(0x5C, cursor);
            cursor += 0x5C;
            w = mp_widget_construct(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 0) {
            p = func_0015DB80(0x60, cursor);
            cursor += 0x60;
            w = func_L00_00710CB8(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 1) {
            p = func_0015DB80(0x74, cursor);
            cursor += 0x74;
            w = func_L00_007110A8(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 2) {
            p = func_0015DB80(0x14B0, cursor);
            cursor += 0x14B0;
            w = func_L00_00711618(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 4) {
            p = func_0015DB80(0x80, cursor);
            cursor += 0x80;
            w = func_L00_007120B8(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (desc->x48[i]->type == 3) {
            p = func_0015DB80(0x7C, cursor);
            cursor += 0x7C;
            w = func_L00_00711F28(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (desc->x48[i]->type == 5) {
            p = func_0015DB80(0x534, cursor);
            cursor += 0x534;
            w = func_L00_007125B8(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 7) {
            p = func_0015DB80(0x10E98, cursor);
            w = func_L00_00713440(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
            cursor += 0x10E98;
        } else if (desc->x48[i]->type == 8) {
            p = func_0015DB80(0xAC, cursor);
            cursor += 0xAC;
            w = func_L00_00714388(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 6) {
            p = func_0015DB80(0x60, cursor);
            cursor += 0x60;
            w = func_L00_007132A0(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (desc->x48[i]->type == 9) {
            p = func_0015DB80(0x80, cursor);
            cursor += 0x80;
            w = func_L00_00714A08(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 10) {
            p = func_0015DB80(0x138, cursor);
            cursor += 0x138;
            w = func_L00_00714E00(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (desc->x48[i]->type == 11) {
            p = func_0015DB80(0x4A0, cursor);
            cursor += 0x4A0;
            w = func_L00_00716828(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (desc->x48[i]->type == 12) {
            p = func_0015DB80(0xF84, cursor);
            cursor += 0xF84;
            w = func_L00_00715710(p, desc->x48[i]);
            screen->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        }
        screen->xB0[i]->xC = screen;
    }
    screen->x244 = cursor;
    screen->x248 = cursor - screen->x24C;
    mp_screen_set_selection(screen, mp_screen_first_selectable(screen), 0);
}

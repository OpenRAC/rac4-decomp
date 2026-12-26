/* cflags: -G0 -fno-strict-aliasing */
/* Centers and shows or hides up to 6 rows of a popup menu dialog, based on the item count. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Rect {
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    s32 f10;
    s32 f14;
    u8 pad18[8];
} Rect;

typedef struct WidgetVt {
    u8 pad0[0x28];
    void (*getRect)(void *, Rect *, Rect *, s32);
} WidgetVt;

typedef struct Widget {
    u8 pad0[8];
    WidgetVt *vt;
    u8 padC[8];
    f32 f14;
    f32 f18;
} Widget;

typedef struct MpListPopupLayout {
    u8 pad0[0x240];
    s32 element_id_base;
    u8 pad244[0x41C];
    s32 count;
} MpListPopupLayout;

extern Widget *gui_element_find_level(s32);
extern s32 gui_element_set_visible(s32, s32);

static __inline__ void init_rect(Rect *r) {
    r->x = 0.0f;
    r->y = 0.0f;
    r->w = 1.0f;
    r->h = 1.0f;
    r->f10 = 0;
    r->f14 = 0;
}

/* Lays out the list popup for up to six entries: shifts its parts to stay centered and shows
   only the rows in use. */
void mp_list_popup_layout(MpListPopupLayout *menu) {
    s32 a0[6] = { 7, 6, 5, 4, 3, 2 };
    s32 a1[6] = { 0xE, 0xD, 0xC, 0xB, 0xA, 9 };
    s32 a2[6] = { 0x14, 0x13, 0x12, 0x11, 0x10, 0xF };
    s32 a3[6] = { 0x20, 0x1F, 0x1E, 0x1D, 0x1C, 0x1B };
    s32 row_count = menu->count;

    if (row_count > 6) {
        row_count = 6;
    }

    if (row_count > 0) {
        Widget *w2[6];
        Widget *w1[6];
        Widget *w3[6];
        Widget *bot[4];
        Widget *top[3];
        Widget *ws7 = 0;
        Widget *wt1 = 0;
        Widget *ws1;
        Widget *ws2;
        Widget *ws3;
        Widget *ws4;
        Widget *ws5;
        Widget *ws6;
        Widget *ws0 = 0;
        Rect r0;
        Rect r1;
        Rect r2;
        Rect r3;
        Rect r4;
        Rect r5;
        Rect r6;
        Rect r7;
        Rect r8;
        Rect r220;
        Rect r240;
        f32 offset;

        { s32 i; for (i = 0; i < 6; i++) {
            w2[i] = gui_element_find_level(menu->element_id_base | a2[i]);
            w1[i] = gui_element_find_level(menu->element_id_base | a1[i]);
            w3[i] = gui_element_find_level(menu->element_id_base | a3[i]);
        } }

        bot[0] = gui_element_find_level(menu->element_id_base | 0x1A);
        bot[1] = gui_element_find_level(menu->element_id_base | 0x19);
        bot[2] = gui_element_find_level(menu->element_id_base | 0x18);
        bot[3] = gui_element_find_level(menu->element_id_base | 0x17);

        top[0] = gui_element_find_level(menu->element_id_base | 0x23);
        top[1] = gui_element_find_level(menu->element_id_base | 0x22);
        top[2] = gui_element_find_level(menu->element_id_base | 0x21);

        ws7 = gui_element_find_level(menu->element_id_base | 0x15);
        wt1 = gui_element_find_level(menu->element_id_base | 0x8);
        ws1 = gui_element_find_level(menu->element_id_base | 0x7);
        ws2 = gui_element_find_level(menu->element_id_base | 0x6);
        ws3 = gui_element_find_level(menu->element_id_base | 0x5);
        ws4 = gui_element_find_level(menu->element_id_base | 0x4);
        ws5 = gui_element_find_level(menu->element_id_base | 0x3);
        ws6 = gui_element_find_level(menu->element_id_base | 0x2);
        ws0 = gui_element_find_level(menu->element_id_base | 0x1);

        init_rect(&r0);
        init_rect(&r1);
        init_rect(&r2);
        init_rect(&r3);
        init_rect(&r4);
        init_rect(&r5);
        init_rect(&r6);
        init_rect(&r7);
        init_rect(&r8);

        ws7->vt->getRect(ws7, &r0, &r1, 0);
        wt1->vt->getRect(wt1, &r0, &r2, 0);
        ws1->vt->getRect(ws1, &r0, &r3, 0);
        ws2->vt->getRect(ws2, &r0, &r4, 0);
        ws3->vt->getRect(ws3, &r0, &r5, 0);
        ws4->vt->getRect(ws4, &r0, &r6, 0);
        ws5->vt->getRect(ws5, &r0, &r7, 0);
        ws6->vt->getRect(ws6, &r0, &r8, 0);

        ws1->f14 = ws0->f14;
        ws1->f18 = ws0->f18;
        ws2->f14 = ws0->f14;
        ws2->f18 = ws0->f18;
        ws3->f14 = ws0->f14;
        ws3->f18 = ws0->f18;
        ws4->f14 = ws0->f14;
        ws4->f18 = ws0->f18;
        ws5->f14 = ws0->f14;
        ws5->f18 = ws0->f18;
        ws6->f14 = ws0->f14;
        ws6->f18 = ws0->f18;

        init_rect(&r220);
        init_rect(&r240);
        w1[0]->vt->getRect(w1[0], &r0, &r220, 0);
        w1[1]->vt->getRect(w1[1], &r0, &r240, 0);

        offset = (r240.y - r220.y) * (f32)(6 - row_count) * 0.5f;

        ws7->f18 += offset;
        { s32 i; for (i = 0; i < 3; i++) {
            top[i]->f18 += offset;
        } }
        wt1->f18 -= offset;
        { s32 i; for (i = 0; i < 4; i++) {
            bot[i]->f18 -= offset;
        } }

        gui_element_set_visible(menu->element_id_base | 1, 0);

        { s32 i; for (i = 0; i < 6; i++) {
            w1[i]->f18 += offset;
            w2[i]->f18 += offset;
            w3[i]->f18 += offset;
            gui_element_set_visible(menu->element_id_base | a0[i], i == row_count - 1);
            gui_element_set_visible(menu->element_id_base | a1[i], i < row_count);
            gui_element_set_visible(menu->element_id_base | a2[i], 0);
            gui_element_set_visible(menu->element_id_base | a3[i], i < row_count);
        } }
    }
}

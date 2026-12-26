#include "common.h"
#include "names/levels.h"

typedef struct MpWidgetVtable {
    u8 pad0[0x1C];
    void (*f1C)(void *);
    void (*set_state)(void *, s32, s32);
    u8 pad24[0x3C - 0x24];
    void (*f3C)(void *, s32);
    u8 pad40[0x4C - 0x40];
    void (*f4C)(void *, s32);
} MpWidgetVtable;

typedef struct MpWidget {
    s32 f0;
    s32 state;
    u8 pad8[0x58 - 0x8];
    MpWidgetVtable *vtable;
} MpWidget;

typedef struct MpMenu {
    s32 f0;
    s32 state;
    u8 pad8[0x14 - 0x8];
    s32 element;
    u8 text;
    u8 pad19[0x5C - 0x19];
    s32 row_count;
    u8 pad60[0xA0 - 0x60];
    s32 fA0[16];
    s32 fE0[16];
    s32 item_count;
    MpWidget *items[256];
    s32 selected_index;
    s32 previous_index;
    s32 first_visible;
} MpMenu;

extern void func_0069D318(s32, void *);
extern s32 func_0069D408(s32, s32);
extern s32 func_L00_0069D028(s32, s32);
extern void mp_menu_clamp_selection(void *obj);

/* Redraw the entries of the list at p: a colour from the mode, then each entry's method. */
void mp_menu_draw(MpMenu *p) {
    u32 col;
    s32 i;
    s32 j;
    s32 idx;
    s32 s5;

    if (p->state != 0) {
        mp_menu_clamp_selection(p);
        if (p->state == 3) {
            col = 0x80808080;
        } else if (p->state == 4) {
            col = 0x80D6CBBE;
        } else if (p->state == 5) {
            col = 0x66A6BEFA;
        } else {
            col = 0x80D6CBBE;
            if (p->state == 6) {
                col = 0x66A6BEFA;
            }
        }
        if (p->element != 0) {
            if (p->text != 0 && p->state != 1) {
                func_L00_0069D028(p->element, 1);
                func_0069D318(p->element, &p->text);
                func_0069D408(p->element, col);
            } else {
                func_L00_0069D028(p->element, 0);
            }
        }
        if (p->item_count == 0) {
            for (i = 0; i < p->row_count; i++) {
                func_L00_0069D028(p->fA0[i], 0);
                func_L00_0069D028(p->fE0[i], 0);
            }
        } else {
            for (j = 0; j < p->row_count; j++) {
                idx = p->first_visible + j;
                if (idx < p->item_count) {
                    s5 = p->items[idx]->state == 3;
                    if (s5 == 0) {
                        if (p->state == 3) {
                            p->items[idx]->vtable->set_state(p->items[idx], 3, 0);
                        } else if (p->state == 5 && idx == p->selected_index) {
                            p->items[idx]->vtable->set_state(p->items[idx], 5, 0);
                        } else {
                            p->items[idx]->vtable->set_state(p->items[idx], 2, 0);
                        }
                    }
                    p->items[idx]->vtable->f3C(p->items[idx], p->fA0[j]);
                    p->items[idx]->vtable->f4C(p->items[idx], p->fE0[j]);
                    p->items[idx]->vtable->f1C(p->items[idx]);
                    if (s5 == 0) {
                        p->items[idx]->vtable->set_state(p->items[idx], 0, 0);
                    }
                } else {
                    func_L00_0069D028(p->fA0[j], 0);
                    func_L00_0069D028(p->fE0[j], 0);
                }
            }
        }
    }
}

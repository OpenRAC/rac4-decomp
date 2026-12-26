#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    void (*set_state)(void *, s32, s32);
} MenuWidgetVtable;
typedef struct {
    s32 pad0;
    s32 state;
    u8 pad8[0x50];
    MenuWidgetVtable *vt;
} MpScreenItem;
typedef struct {
    u8 pad0[0xB0];
    MpScreenItem *items[(0x230 - 0xB0) / 4];
    s32 focused_item;
} MpScreen;
void func_005E64A8(s32); /* extern */
/* Moves the selection to slot `slot`: the old widget goes to state 4 and the new one to state 5,
   or the selection becomes none if it cannot be selected. Returns the old slot and plays a
   sound. */
s32 mp_screen_set_selection(MpScreen *screen, s32 slot, s32 arg) {
    s32 old_slot;
    MpScreenItem *old_widget;
    MpScreenItem *new_widget;

    old_slot = screen->focused_item;
    if (old_slot >= 0) {
        old_widget = screen->items[old_slot];
        if (old_widget->state >= 4) {
            old_widget->vt->set_state(old_widget, 4, 0);
        }
    }
    screen->focused_item = slot;
    if (slot >= 0) {
        new_widget = screen->items[slot];
        if (new_widget->state >= 4) {
            new_widget->vt->set_state(new_widget, 5, arg);
        } else {
            screen->focused_item = -1;
        }
    }
    func_005E64A8(1);
    return old_slot;
}

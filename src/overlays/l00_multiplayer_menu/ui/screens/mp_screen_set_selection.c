#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    void (*unk20)(void *, s32, s32);
} Type2;
typedef struct {
    s32 pad0;
    s32 unk4;
    u8 pad8[0x50];
    Type2 *unk58;
} Type1;
typedef struct {
    u8 pad0[0xB0];
    Type1 *unkB0[(0x230 - 0xB0) / 4];
    s32 unk230;
} Type0;
void func_005E64A8(s32); /* extern */
/* Moves the selection to slot `slot`: the old widget goes to state 4 and the new one to state 5,
   or the selection becomes none if it cannot be selected. Returns the old slot and plays a
   sound. */
s32 mp_screen_set_selection(Type0 *screen, s32 slot, s32 arg) {
    s32 old_slot;
    Type1 *old_widget;
    Type1 *new_widget;

    old_slot = screen->unk230;
    if (old_slot >= 0) {
        old_widget = screen->unkB0[old_slot];
        if (old_widget->unk4 >= 4) {
            old_widget->unk58->unk20(old_widget, 4, 0);
        }
    }
    screen->unk230 = slot;
    if (slot >= 0) {
        new_widget = screen->unkB0[slot];
        if (new_widget->unk4 >= 4) {
            new_widget->unk58->unk20(new_widget, 5, arg);
        } else {
            screen->unk230 = -1;
        }
    }
    func_005E64A8(1);
    return old_slot;
}

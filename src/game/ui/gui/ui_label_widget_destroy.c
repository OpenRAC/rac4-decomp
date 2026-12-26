#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Stores the address of `ui_widget_vtable` at +8 of the first argument; calls func_0015DB88 when the low bit of the second is set. */
extern void func_0015DB88(int *arg0, int arg1);
extern u8 ui_widget_vtable[];

/* Label widget destructor: restores the base widget vtable and frees the widget when bit 0 of
   flags is set. */
void ui_label_widget_destroy(int *widget, s32 flags) {
    s32 temp_a1;

    temp_a1 = flags & 1;
    *(u8 **)((u8 *)widget + 0x8) = ui_widget_vtable;
    if (temp_a1 != 0) {
        func_0015DB88(widget, temp_a1);
    }
}

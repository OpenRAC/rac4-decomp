#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_0015DB88(int *arg0, int arg1);
extern u8 ui_widget_vtable[];

// Stores the address of `ui_widget_vtable` at offset 8 of arg0; calls func_0015DB88 when bit 0 of arg1 is set.
void ui_image_widget_destroy(s32 *arg0, s32 arg1) {
    s32 temp;

    arg0[2] = (s32)ui_widget_vtable;
    temp = arg1 & 1;
    if (temp != 0) {
        func_0015DB88(arg0, temp);
    }
}

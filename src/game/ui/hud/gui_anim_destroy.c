#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_0015DB88(int *arg0, int arg1);
extern u8 ui_widget_vtable[];

// Stores the address of `ui_widget_vtable` at offset 8 of arg0, then calls func_0015DB88 when arg1 is odd.
void gui_anim_destroy(u8 *arg0, s32 arg1) {
    *(u8 **)(arg0 + 0x8) = ui_widget_vtable;
    if (arg1 & 1) {
        func_0015DB88((int *)arg0, arg1 & 1);
    }
}

#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_widget_vtable[];

// Clear the first word of the argument and store the address of `ui_widget_vtable` in its second word.
void *ui_widget_construct(void *arg0) {
    *(s32 *)arg0 = 0;
    *(u8 **)((u8 *)arg0 + 8) = ui_widget_vtable;
    return arg0;
}

#include "common.h"
#include "names/game_data.h"

extern void func_0015DB88(void);
extern u8 ui_widget_vtable[];

/* Store address of `ui_widget_vtable` to arg0+8, then conditionally call func_0015DB88 if arg1 & 1 != 0 */
void func_004FEE38(void *arg0, s32 arg1) {
    *(void **)((char *)arg0 + 8) = ui_widget_vtable;

    if ((arg1 & 1) != 0) {
        func_0015DB88();
    }
}

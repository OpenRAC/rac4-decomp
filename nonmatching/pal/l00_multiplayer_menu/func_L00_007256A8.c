/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 30/204 (22 words differ). The screen and menu-state pointers exchange saved registers, changing the
 * guard branch and register restores.
 * Uses the shared menu global declaration and the matched pointer-returning request methods. The global and
 * both call relocations agree. In mode 3 it refreshes the selected ID. It sends a changed nonnegative ID when
 * the profile allows requests.
 * Run python3 tools/check_func.py --version pal func_L00_007256A8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_007256A8.c --diff.
 */
#include "common.h"

#include "pal/global_002234A4.h"
extern u8 *func_L00_0077BD18(u8 *, s32);
extern u8 *func_L00_0077BAC0(u8 *, s32);

/* When mode is 3, refresh the selected id and push it to the list widget. */
void func_L00_007256A8(u8 *obj) {
    void *menu;
    u8 *self;
    u8 *widget;
    u8 *panel;
    void *child;
    s32 idx;
    s32 cur;
    s32 *ids;

    menu = D_002234A4;
    self = obj;
    widget = *(u8 **)((u8 *)menu + 0x5C);
    if (*(s32 *)(self + 0x230) == 3) {
        child = *(void **)(self + 0xBC);
        idx = (*(s32 (**)(void *))(*(u8 **)((u8 *)child + 0x58) + 0xA8))(child);
        if (idx >= 0) {
            child = *(void **)(self + 0xBC);
            idx = (*(s32 (**)(void *))(*(u8 **)((u8 *)child + 0x58) + 0xA8))(child);
            ids = (s32 *)(self + 0x280);
            *(s32 *)(self + 0x38C) = ids[idx];
        }
    }
    panel = *(u8 **)((u8 *)menu + 0x3C);
    if (panel[0x3D8] == 0) {
        cur = *(s32 *)(self + 0x38C);
        if (cur >= 0 && cur != *(s32 *)(self + 0x388)) {
            func_L00_0077BD18(widget, cur);
            func_L00_0077BAC0(widget, *(s32 *)(self + 0x38C));
            *(s32 *)(self + 0x388) = *(s32 *)(self + 0x38C);
        }
    }
}

#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 func_00540020(s32);
extern void func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern s32 gui_element_get_visible_level(s32 key, u8 *out);
extern s32 command_menu_root_ids[];
// Switch context to arg0, query its table entry into a byte, restore context and return the byte.
u8 command_menu_is_visible(s32 arg0) {
    u8 out;
    s32 old;
    s32 idx;

    out = 0;
    old = func_L00_0069DC90();
    func_L00_0069DC48(arg0);
    idx = func_00540020(arg0);
    gui_element_get_visible_level(command_menu_root_ids[idx], &out);
    func_L00_0069DC48(old);
    return out;
}

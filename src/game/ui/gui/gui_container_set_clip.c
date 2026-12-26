#include "common.h"
#include "names/game.h"

extern void gui_group_set_flag(s32, s32, s32);

/* Thin wrapper: forwards arg0 to `gui_group_set_flag`, forces its second argument to 1, and passes arg1 as the third. */
void gui_container_set_clip(s32 arg0, s32 arg1) {
    gui_group_set_flag(arg0, 1, arg1);
}

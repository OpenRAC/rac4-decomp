#include "common.h"
#include "names/game.h"

extern void ui_message_box_close(s32 index);
extern s32 func_004A1DE0();
s32 D_0021F668 = 0;

/* Calls `ui_message_box_close`(0) when a flag is set and func_004A1DE0 returns nonzero. */
void func_004A1E28(void) {
    if (D_0021F668 != 0) {
        if (func_004A1DE0() != 0) {
            ui_message_box_close(0);
        }
    }
}

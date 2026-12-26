#include "common.h"
#include "names/game.h"

extern void ui_message_box_open(s32, s32, void (*)(void *), s32, f32, s32, s32, s32);
extern u8 D_0021EE18;

/* Calls `ui_message_box_open` with 0 when D_0021EE18 is set, else 4, followed by the caller's arguments,
   a value of -1.0 and the constants 0 and 1. */
void save_dialog_open_box(s32 arg0, void (*arg1)(void *), s32 arg2, s32 arg3) {
    ui_message_box_open((D_0021EE18 != 0) ? 0 : 4, arg0, arg1, arg2, -1.0f, arg3, 0, 1);
}

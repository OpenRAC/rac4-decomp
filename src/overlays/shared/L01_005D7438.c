#include "common.h"
#include "names/levels.h"

extern void hud_message_show(s32, s32, s32);
/* Calls the message setup with a third argument of -1. */
void func_L01_005D7438(s32 a0, s32 a1) {
    hud_message_show(a0, a1, -1);
}

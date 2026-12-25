#include "common.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

/* Clears the memory card screen's reply to 0. */
void func_L00_005D72D8(void) {
    memcard_screen_reply = 0;
}

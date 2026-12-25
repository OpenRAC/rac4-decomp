#include "common.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

/* Stores the memory card screen's reply. */
void func_L00_005D72D0(s32 reply) {
    memcard_screen_reply = reply;
}

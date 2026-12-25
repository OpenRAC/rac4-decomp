#include "common.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

/* Stores the player's answer to the memory card prompt. */
void func_00465F10(s32 reply) {
    memcard_screen_reply = reply;
}

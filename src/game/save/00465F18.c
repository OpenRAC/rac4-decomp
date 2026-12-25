#include "common.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

/* Clears the memory card prompt answer. */
void func_00465F18(void) {
    memcard_screen_reply = 0;
}

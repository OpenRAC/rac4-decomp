#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

/* Clears the memory card screen's reply to 0. */
void memcard_screen_clear_reply_level(void) {
    memcard_screen_reply = 0;
}

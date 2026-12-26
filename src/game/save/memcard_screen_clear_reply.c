#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

/* Clears the memory card prompt answer. */
void memcard_screen_clear_reply(void) {
    memcard_screen_reply = 0;
}

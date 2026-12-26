#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

/* Stores the memory card screen's reply. */
void memcard_screen_set_reply_level(s32 reply) {
    memcard_screen_reply = reply;
}

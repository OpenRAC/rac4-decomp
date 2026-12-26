#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

/* Stores the player's answer to the memory card prompt. */
void memcard_screen_set_reply(s32 reply) {
    memcard_screen_reply = reply;
}

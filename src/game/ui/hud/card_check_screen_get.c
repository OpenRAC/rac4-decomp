#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char card_check_screen[];
extern char card_check_screen_enter[];
extern char card_check_screen_exit[];
extern char card_check_update[];

s32 card_check_screen_initialized = 0;

/* Initialize the referenced object once and return it. */
void *card_check_screen_get(void) {
    if (card_check_screen_initialized == 0) {
        gui_screen_init((s32 *)card_check_screen, (s32)card_check_screen_enter, (s32)card_check_screen_exit, (s32)card_check_update, 0, 0);
        card_check_screen_initialized = 1;
    }
    return card_check_screen;
}

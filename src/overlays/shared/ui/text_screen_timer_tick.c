#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 timer_tick(void *);
extern s32 text_screen_timer[];

/* Ticks the text screen's frame timer. */
void text_screen_timer_tick(void) {
    timer_tick(&text_screen_timer[0]);
}

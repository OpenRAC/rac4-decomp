#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern char hud_health[];
extern void fill_words(void *p, s32 v, s32 n);

/* Clears the health HUD records of all players. */
void hud_health_clear_all(void) {
    fill_words(hud_health, 0, 0x140);
}

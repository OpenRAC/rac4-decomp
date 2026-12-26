#include "common.h"
#include "names/levels.h"

extern void squad_bot_set_weapon_model(void *, unsigned char, int, int);
extern void moby_motion_reset(void *);

/* Puts the bot back into working order: full health and its class's collision, and two parts (1
   and 2) are set up again. */
void squad_bot_revive(char *moby) {
    char *vars = *(char **)(moby + 0xAC);
    moby_motion_reset(moby);
    *(int *)(vars + 0x290) = 0;
    *(float *)(vars + 0x50) = (float)*(int *)(vars + 0x54);
    *(int *)(moby + 0x98) = *(int *)(*(char **)(moby + 0x24) + 0x10);
    squad_bot_set_weapon_model(moby, 1, 0, 0);
    squad_bot_set_weapon_model(moby, 2, 0, 0);
}

#include "common.h"
#include "names/game.h"

/* Clears the effect's owner and second word and sets the byte at +0x30 to 0xFF. */
void effect_clear_owner(char *effect) {
    char *vars = *(char **)(effect + 172);
    *(s32 *)(vars + 112) = 0;
    *(s32 *)(vars + 116) = 0;
    *(u8 *)(effect + 48) = 255;
}

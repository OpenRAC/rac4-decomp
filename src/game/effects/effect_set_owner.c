#include "common.h"
#include "names/game.h"

/* Stores the effect's owner and a second word in its pvars and sets the byte at +0x30 to 0xFF. */
void effect_set_owner(char *effect, s32 owner, s32 value) {
    char *vars = *(char **)(effect + 0xAC);
    *(s32 *)(vars + 0x70) = owner;
    *(s32 *)(vars + 0x74) = value;
    *(unsigned char *)(effect + 0x30) = 0xFF;
}

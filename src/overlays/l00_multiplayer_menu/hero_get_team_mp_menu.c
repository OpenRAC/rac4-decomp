#include "common.h"
#include "names/levels.h"

/* Returns the word at offset 0x2F14 of the object. */
s32 hero_get_team_mp_menu(void *object) {
    return *(s32 *)((u8 *)object + 12052);
}

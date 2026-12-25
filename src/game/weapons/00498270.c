#include "common.h"
#include "names/core.h"
#include "names/game.h"
typedef struct {
    u8 gap[6];
    s16 primary, secondary;
} Descriptor;
typedef struct {
    u8 gap[0x26E4];
    void *inventory;
} Hero;
typedef struct {
    char text[64];
} Buffer;
extern Buffer D_002F31B8[];
extern const char D_0021F590[];
extern Descriptor *weapon_def_get(s32, s32);
extern const char *text_get(s32);
extern Hero *local_hero_get(s32);
extern s32 weapon_get_level(void *, s32), libc_sprintf(char *, const char *, ...);
/* Returns the display name of a weapon or gadget for a player, choosing one of two text ids.
   When numbered and the upgrade level reaches minimum, the level plus 1 is appended in the
   player's text buffer. */
const char *func_00498270(s32 player, s32 item, s32 numbered, s32 use_primary_text, s32 minimum)
{
    const char *result = (D_002F31B8 + player)->text;
    const char *text;
    Hero *hero;
    s32 level;
    if (use_primary_text)
        text = text_get(weapon_def_get(item, 0)->primary);
    else
        text = text_get(weapon_def_get(item, 0)->secondary);
    hero = local_hero_get(player);
    level = 0;
    if (hero && hero->inventory)
        level = weapon_get_level(hero->inventory, item);
    if (level >= minimum) {
        if (numbered)
            libc_sprintf((char *)result, D_0021F590, text, level + 1);
        else
            result = text;
    } else
        result = text;
    return result;
}

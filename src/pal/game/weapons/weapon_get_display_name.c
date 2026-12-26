#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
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
extern Buffer weapon_display_name_buffers[];
extern const char weapon_level_name_format[];
extern Descriptor *weapon_def_get_pal(s32, s32);
extern const char *text_get(s32);
extern Hero *local_hero_get_pal(s32);
extern s32 weapon_get_level_pal(void *, s32), libc_sprintf(char *, const char *, ...);
/* Returns the display name of a weapon or gadget for a player, choosing one of two text ids.
   When numbered and the upgrade level reaches minimum, the level plus 1 is appended in the
   player's text buffer. */
const char *weapon_get_display_name(s32 player, s32 item, s32 numbered, s32 use_primary_text, s32 minimum)
{
    const char *result = (weapon_display_name_buffers + player)->text;
    const char *text;
    Hero *hero;
    s32 level;
    if (use_primary_text)
        text = text_get(weapon_def_get_pal(item, 0)->primary);
    else
        text = text_get(weapon_def_get_pal(item, 0)->secondary);
    hero = local_hero_get_pal(player);
    level = 0;
    if (hero && hero->inventory)
        level = weapon_get_level_pal(hero->inventory, item);
    if (level >= minimum) {
        if (numbered)
            libc_sprintf((char *)result, weapon_level_name_format, text, level + 1);
        else
            result = text;
    } else
        result = text;
    return result;
}

#include "common.h"
#include "names/game.h"
extern s32 gui_context_current(void);
extern char *local_hero_get(s32);
extern const char *text_get(s32);
extern s32 weapon_get_level(void *, s32);
/* Returns the text for the player's setting 1: ids 0x33A9 to 0x33AC for values 0 to 3, else
   0x33AD. */
const char *item_select_setting_text(void)
{
    char *p = local_hero_get(gui_context_current());
    const char *result = text_get(-1);
    switch (weapon_get_level(*(void **)(p + 0x26E4), 1)) {
    case 0:
        result = text_get(0x33A9);
        break;
    case 1:
        result = text_get(0x33AA);
        break;
    case 2:
        result = text_get(0x33AB);
        break;
    case 3:
        result = text_get(0x33AC);
        break;
    default:
        result = text_get(0x33AD);
        break;
    }
    return result;
}

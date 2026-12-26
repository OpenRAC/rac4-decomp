#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern char *local_hero_get(s32);
extern const char *text_get(s32);
extern s32 weapon_get_level(void *, s32);

/* Select the label associated with the current inventory state. */
const char *item_select_get_level_item_name(void)
{
    char *p = local_hero_get(gui_context_current());
    const char *result = text_get(-1);
    switch (weapon_get_level(*(void **)(p + 0x26E4), 1)) {
    case 0:
        result = text_get(0x33B1);
        break;
    case 1:
        result = text_get(0x33B2);
        break;
    case 2:
        result = text_get(0x33B3);
        break;
    case 3:
        result = text_get(0x33B4);
        break;
    default:
        result = text_get(0x33B5);
        break;
    }
    return result;
}

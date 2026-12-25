#include "common.h"
#include "names/pal/core.h"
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
extern Buffer D_002F32B8[];
extern const char D_0021F630[];
extern Descriptor *func_0054A290(s32, s32);
extern const char *func_0045E850(s32);
extern Hero *func_00511CC0(s32);
extern s32 func_005492C0(void *, s32), libc_sprintf(char *, const char *, ...);
/* Returns the display name of a weapon or gadget for a player, choosing one of two text ids.
   When numbered and the upgrade level reaches minimum, the level plus 1 is appended in the
   player's text buffer. */
const char *func_00498FA8(s32 player, s32 item, s32 numbered, s32 use_primary_text, s32 minimum)
{
    const char *result = (D_002F32B8 + player)->text;
    const char *text;
    Hero *hero;
    s32 level;
    if (use_primary_text)
        text = func_0045E850(func_0054A290(item, 0)->primary);
    else
        text = func_0045E850(func_0054A290(item, 0)->secondary);
    hero = func_00511CC0(player);
    level = 0;
    if (hero && hero->inventory)
        level = func_005492C0(hero->inventory, item);
    if (level >= minimum) {
        if (numbered)
            libc_sprintf((char *)result, D_0021F630, text, level + 1);
        else
            result = text;
    } else
        result = text;
    return result;
}

#include "common.h"
#include "names/game.h"

extern const s32 D_L00_004B24F8[];
extern const char *text_get(s32 id);

/* Resolve the localized display text for the selected index. */
const char *func_L00_00620498(s32 index)
{
    return text_get(D_L00_004B24F8[index]);
}

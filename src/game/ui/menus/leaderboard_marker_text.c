#include "common.h"
#include "names/game.h"

extern const char *text_get(s32);

/* Select the localized string for the requested category. */
const char *leaderboard_marker_text(s32 category)
{
    const char *result = text_get(0x31DF);
    switch (category) {
    case 0:
        result = text_get(0x31E0);
        break;
    case 1:
        result = text_get(0x31E1);
        break;
    case 2:
        result = text_get(0x31DF);
        break;
    }
    return result;
}

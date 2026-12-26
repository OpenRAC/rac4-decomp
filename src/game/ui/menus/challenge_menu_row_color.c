#include "common.h"
#include "names/game.h"

/* Choose the packed color from the three state flags and the selection. */
typedef struct {
    u8 shut, done, is_new;
} ChallengeListEntry;
/* Returns the row color: dark for a shut entry, else by the override argument, the new mark and
   the done mark. */
u32 challenge_menu_row_color(ChallengeListEntry *entry, s32 warn)
{
    if (entry->shut)
        return 0x80404040;
    if (warn)
        return 0x808080F0;
    if (entry->is_new)
        return 0x8080F0F0;
    {
        u32 result = 0x80808080;
        if (!entry->done)
            result = 0x80D0D0D0;
        return result;
    }
}

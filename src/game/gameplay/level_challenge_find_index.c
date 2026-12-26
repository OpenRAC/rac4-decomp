#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 key;
    u8 pad04[0x2C];
} LevelChallengeDef;

extern LevelChallengeDef level_challenge_defs[];

/* Returns the index of the record among 189 in `level_challenge_defs` whose first word equals the key, or 0
   if none does. The first argument is unused. */
s32 level_challenge_find_index(s32 unused, s32 key)
{
    LevelChallengeDef *entry = level_challenge_defs;
    s32 i;

    for (i = 0; i < 189; i++, entry++) {
        if (entry->key == key) {
            return i;
        }
    }
    return 0;
}

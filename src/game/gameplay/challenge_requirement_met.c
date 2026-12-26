/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/gameplay/challenge_requirement_met.c, with the US names. */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct {
    s32 f0, type, level, total;
} ChallengeRequirement;
typedef struct {
    u8 pad[0x21];
    u8 a, b, c, d, e;
    u8 pad26[0x10];
    s16 total;
} State;
extern State player_progress;
/* Returns 1 if the player record meets a requirement: for types 1 to 5 the matching counter is
   at least the required amount, and in all cases the 16-bit total is at least the required
   total. */
s32 challenge_requirement_met(ChallengeRequirement *requirement)
{
    if (requirement->type == 1 && player_progress.a < requirement->level)
        return 0;
    if (requirement->type == 2 && player_progress.b < requirement->level)
        return 0;
    if (requirement->type == 3 && player_progress.c < requirement->level)
        return 0;
    if (requirement->type == 4 && player_progress.d < requirement->level)
        return 0;
    if (requirement->type == 5 && player_progress.e < requirement->level)
        return 0;
    return player_progress.total >= requirement->total;
}

#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern void *mp_session;

typedef struct MatchSetup {
    u8 pad00[0x124];
    f32 ratings[20];
    s32 account_ids[10];
} MatchSetup;

extern MatchSetup *match_setup;

extern s32 mp_skill_slot_in_use(s32 arg0);
extern s32 mp_ladder_read_stats(s32 arg0, s32 id, s32 which, void *buf);

/* For each slot i < 10 accepted by `mp_skill_slot_in_use`: out[i] = (s32)f124[i] of `match_setup` when it is set, else word `column` of the `mp_ladder_read_stats` block for key f174[i] (read through the null pointer, as retail does). */
void mp_skill_collect_ratings(s32 column, s32 *out)
{
    s32 service = *(s32 *)((u8 *)mp_session + 0x50);
    s32 stats[100];
    s32 i;

    for (i = 0; i < 10; i++) {
        if (mp_skill_slot_in_use(i) != 0) {
            MatchSetup *roster = match_setup;

            if (roster != 0) {
                out[i] = roster->ratings[i];
            } else if (mp_ladder_read_stats(service, roster->account_ids[i], 0, stats)) {
                out[i] = stats[column];
            }
        }
    }
}

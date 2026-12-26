#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct MatchSetup {
    u8 pad00[0x124];
    f32 ratings[20];
    s32 account_ids[10];
} MatchSetup;

extern MatchSetup *D_L00_0021E070;

extern s32 mp_skill_slot_in_use_ntsc(s32 arg0);
extern s32 mp_ladder_read_stats(s32 arg0, s32 id, s32 which, void *buf);

/* For each slot i < 10 accepted by `mp_skill_slot_in_use_ntsc`: out[i] = (s32)f124[i] of D_L00_0021E070 when it is set, else word `column` of the `mp_ladder_read_stats` block for key f174[i] (read through the null pointer, as retail does). */
void mp_skill_collect_ratings(s32 column, s32 *out)
{
    s32 service = *(s32 *)((u8 *)mp_session_pal + 0x50);
    s32 stats[100];
    s32 i;

    for (i = 0; i < 10; i++) {
        if (mp_skill_slot_in_use_ntsc(i) != 0) {
            MatchSetup *roster = D_L00_0021E070;

            if (roster != 0) {
                out[i] = roster->ratings[i];
            } else if (mp_ladder_read_stats(service, roster->account_ids[i], 0, stats)) {
                out[i] = stats[column];
            }
        }
    }
}

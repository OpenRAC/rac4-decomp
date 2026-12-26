#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 game_state;
typedef struct {
    s32 f0;
    s32 start_time;
    u8 pad08[0x578];
} MatchStats;
extern MatchStats match_stats;

/* Select the object status through the ordered state and lookup regions. */
s32 hero_net_is_responsive(void *object)
{
    s32 selected = 0;

    if (online_session_state_pal.f258 == 0)
        goto inspect_mode;
return_one:
    return 1;

inspect_mode:
    if (game_state == 0xF)
        goto return_one;

    if (object != NULL) {
        if (*(u8 *)((u8 *)object + 0x266D) != 0) {
            selected = 1;
            if (online_session_state_pal.f1C >= 2) {
                u32 current = online_session_state_pal.region20.words.f218;
                s32 limit = *(s32 *)((u8 *)&online_session_state_pal + 0x7F4);
                if (limit < (s32)(current - 0x7D0U)) {
                    if (match_stats.start_time >= 1)
                        selected = 0;
                }
            }
        } else {
            u32 *descriptor = *(u32 **)((u8 *)object + 0x2F28);
            u32 current = online_session_state_pal.region20.words.f218;
            u32 offset = *descriptor;
            u8 entry = online_session_state_pal.f6C9[offset];
            s32 previous = *(s32 *)((u8 *)&online_session_state_pal + (entry << 2) + 0x7CC);
            current -= (u32)previous;
            selected = (s32)current < 0x5DD;
        }
    }
    return selected;
}

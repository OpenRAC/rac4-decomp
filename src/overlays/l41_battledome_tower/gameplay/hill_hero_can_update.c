#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern Type4 online_session_state;

extern s32 D_L41_0036D604[];
extern s32 hero_net_is_responsive(void *);

/* Reports whether the profile clock and the object's mode still allow an update. */
s32 hill_hero_can_update(u8 *arg0)
{
    s32 result = 1;

    if (online_session_state.f258 == 0 && online_session_state.f1C >= 2) {
        s32 mark = (s32)online_session_state.region20.words.f218;
        s32 other = *(s32 *)((u8 *)&online_session_state + 0x7F4);

        if (other < mark - 0xBB8) {
            s32 clock = D_L41_0036D604[0];

            if (clock > 0 && clock + 0x61A8 < mark)
                result = 0;
        }
    }
    if (arg0 != NULL) {
        s64 flag = 0;

        if (*(s32 *)(arg0 + 0x25CC) != 0x9B) {
            s32 *child = *(s32 **)(arg0 + 0x2F28);

            if (child != NULL) {
                s32 bits = child[1] != 0;

                flag = bits;
            }
        }
        if (flag == 0)
            result = 0;
        if (hero_net_is_responsive(arg0) == 0)
            result = 0;
    }
    return result;
}

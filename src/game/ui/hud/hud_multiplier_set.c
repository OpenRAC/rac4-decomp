#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x3D];
    u8 v3D;
    u8 pad1[6];
    f32 v44;
    u8 v48[4];
    s32 v4C;
} MultiplierHud;

extern MultiplierHud hud_counter_states_short[];
extern u8 hud_multiplier_format[];

/* Records a player's multiplier count; from 2 up it formats the number, shows the readout and
   restarts its pop animation. */
void hud_multiplier_set(s32 player, s32 count)
{
    MultiplierHud *counter = &hud_counter_states_short[player];

    if (count != counter->v4C) {
        counter->v4C = count;
        counter->v3D = count >= 2 ? 1 : 0;
        if (counter->v3D) {
            libc_sprintf((s8 *)counter->v48, (s8 *)hud_multiplier_format, count);
            counter->v44 = 1.0f;
        }
    }
}

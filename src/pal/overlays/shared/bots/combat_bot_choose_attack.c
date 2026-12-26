/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
extern s32 combat_bot_find_waiting_peer(const u8 *);
extern s32 rand_below(s32);
extern vu0_q combat_bot_get_target_position(u8 *);
extern f32 combat_bot_attack_ranges[][2];
extern s32 timer_tick_pal(s32 *);

/* Picks an attack, 0 to 2, at random among those whose distance range holds the target; when
   another check passes it picks only 1 or 2. */
s32 combat_bot_choose_attack(u8 *moby) {
    vu0_q vec[1];
    s32 choice;
    s32 mask, count, i;
    vu0_q delta;
    f32 dist;
    if (combat_bot_find_waiting_peer(moby))
        return rand_below(4) ? 1 : 2;
    mask = 0;
    count = 0;
    delta = combat_bot_get_target_position(moby);
    delta = vu0_sub_xyz(*(vu0_q *)(moby + 0x10), delta);
    vec[0] = vu0_sum_xy(vu0_mul(delta, delta));
    dist = vec_x(vec[0]);
    for (i = 0; i < 3; i++) {
        f32 lo = combat_bot_attack_ranges[i][0];
        if (lo * lo <= dist && dist <= combat_bot_attack_ranges[i][1] * combat_bot_attack_ranges[i][1]) {
            count++;
            mask |= 1 << i;
        }
    }
    choice = rand_below(count + 1);
    {
        s32 j, bit;
        for (j = 0; j < 3; j++) {
            bit = 1 << j;
            if ((mask & bit) && timer_tick_pal(&choice))
                return j;
        }
    }
    return rand_below(3);
}

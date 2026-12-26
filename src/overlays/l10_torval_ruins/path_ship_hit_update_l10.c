/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

/* Joins two vector halves into one quadword. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

extern void target_list_update(void *);
extern void moby_handle_hit(void *);
extern void sound_play_moby(s32, s32, void *);
extern void path_ship_note_hit_l10(void *, void *, vu0_q);

/* Runs the path ship's hit handling: when its health changes and is still above zero, plays
   sound 5 and runs a reaction along the direction from the ship to the moby in pvars +0x218, or
   straight up when there is none. */
void path_ship_hit_update_l10(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 old_health;
    u8 scratch[0x30] __attribute__((aligned(16)));

    target_list_update(moby);
    old_health = *(f32 *)(vars + 0x200);
    moby_handle_hit(moby);
    if (old_health != *(f32 *)(vars + 0x200) && 0.0f < *(f32 *)(vars + 0x200)) {
        vu0_q *direction = (vu0_q *)(scratch + 0x20);

        *(vu0_q *)(scratch + 0x20) = join(vu0_xy_const(0x3F800000, 0), vu0_z_const(0));
        if (*(u8 **)(vars + 0x218)) {
            vu0_q to_attacker = vu0_sub_xyz(*(vu0_q *)(*(u8 **)(vars + 0x218) + 0x10), *(vu0_q *)(moby + 0x10));
            vu0_q sum;
            s32 bits;
            *direction = to_attacker;
            sum = vu0_sum_xyz(vu0_square(to_attacker), vu0_ones());
            __asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(sum));
            vu0_finish_unit_direction((vu0_q *)(scratch + 0x20), (vu0_q *)scratch, (vu0_q *)(scratch + 0x10), sum, bits);
        }
        sound_play_moby(5, 0, moby);
        path_ship_note_hit_l10(moby, vars, *(vu0_q *)(scratch + 0x20));
    }
}

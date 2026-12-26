/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x344];
    s32 level;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 D_002239D0;

extern s32 player_update_effect_detail_rating(s32);
extern s32 rand_int(s32, s32);
extern void dirt_burst_throw_bits(vu0_q, s32);
extern void dirt_burst_throw_sprites(vu0_q, s32, s32, s32, s32, f32, f32);
extern vu0_q quaternion_half_turn_between(void *, vu0_q, vu0_q, s32);
extern f32 rand_angle(void);
extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);
extern void ring_effect_spawn_pair(vu0_q, vu0_q);

/* Throws dirt and debris from a point, in amounts that grow with the object's level, about one direction. */
void flail_strike_debris_spawn(Moby *moby, vu0_q position, vu0_q direction)
{
    Vars *vars = moby->vars;
    s32 low = player_update_effect_detail_rating(vars->level) * 4;
    vu0_q side;
    vu0_q axis[1];
    vu0_q turn[1];
    vu0_q out[1];

    dirt_burst_throw_bits(position, rand_int(low, player_update_effect_detail_rating(vars->level) * 6));
    {
        s32 near = player_update_effect_detail_rating(vars->level) << 3;
        s32 far = player_update_effect_detail_rating(vars->level) * 3;
        dirt_burst_throw_sprites(position, near, 0x14, 2, 0, 4.0f, 0.0f);
        dirt_burst_throw_sprites(position, far, 0x19, 3, 1, 1.0f, 0.75f);
    }
    side = quaternion_half_turn_between(&D_002239D0, direction, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0)), 1);
    turn[0] = vu0_axis_quat(direction, rand_angle() * 0.5f);
    axis[0] = side;
    quat_multiply(out, axis, turn);
    ring_effect_spawn_pair(position, out[0]);
}

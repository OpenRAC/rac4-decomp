/* cflags: @stackargs -mvu0-use-vf0-vf2 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x9C];
    u16 cls;
} Moby;

/* One hit for the damage queue. */
typedef struct {
    vu0_q push;
    Moby *attacker;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 cls;
    f32 damage;
    s32 f20;
    s32 pad24;
    s32 f28;
    s32 pad2C;
} ListDamageRecord;

extern f32 math_atan2(f32, f32);
extern void moby_damage_queue(Moby *, ListDamageRecord *);

void moby_damage_queue_list(Moby *attacker, vu0_q centre, Moby **targets, s32 count, Moby *ignore, s32 flags, s32 type, s32 mode,
                       s32 extra, f32 damage, f32 push, f32 lift) STACK_ARGS;

/* Hits every object of a list but one: each gets the damage and a push away from the centre and upwards. */
void moby_damage_queue_list(Moby *attacker, vu0_q centre, Moby **targets, s32 count, Moby *ignore, s32 flags, s32 type, s32 mode,
                       s32 extra, f32 damage, f32 push, f32 lift)
{
    s32 i;
    ListDamageRecord hit;
    f32 wave[2];
    vu0_q at;

    if (count > 0) {
        Moby **target = targets;

        at = centre;
        i = count;
        do {
        if ((*target) != ignore) {
            vu0_q turn;
            s32 state;

            hit.attacker = attacker;
            hit.cls = attacker->cls;
            hit.flags = flags;
            hit.damage = damage;
            hit.f20 = flags;
            hit.f18 = type;
            hit.f19 = mode;
            hit.f28 = extra;
            turn = vu0_call_c60(math_atan2(vec_x((*target)->pos) - vec_x(at), vec_y((*target)->pos) - vec_y(at)), state);
            vu0_lanes_xy(turn, wave);
            hit.push = vu0_set_xyz(hit.push, vu0_join(vu0_quad_floats(wave[1] * push, wave[0] * push), vu0_pair_const(0, 0)));
            ((f32 *)&hit.push)[2] = lift;
            ((f32 *)&hit.push)[3] = 5627.9248f;
            moby_damage_queue((*target), &hit);
        }
        target++;
        } while (--i != 0);
    }
}

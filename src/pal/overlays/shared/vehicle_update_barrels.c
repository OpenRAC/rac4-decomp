/* cflags: @divpad -mvu0-use-vf0-vf5 -malign-loops=2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x1A0];
    s32 held;
    s32 pressed;
} Pad;

typedef struct {
    u8 pad0000[0x2F00];
    Pad *pad;
} Hero;

typedef struct {
    u8 pad000[0x2B8];
    Hero *hero;
} Seat;

typedef struct {
    u8 pad000[0x248];
    s32 side;
    s32 timer;
    u8 pad250[0x18];
    Seat *seat;
    u8 pad26C[4];
    vu0_q f270;
    u8 pad280[0x100];
    vu0_q aim;
} Vars;

typedef struct {
    u8 pad00[0x54];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0x56];
    Vars *vars;
} Moby;

extern s32 rumble_start_id(s32, void *);
extern s32 timer_tick_pal(s32 *);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern void moby_set_anim_frame_pal(Moby *, s32, f32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern s32 shot_net_note_fired(Hero *, s32, u8, s32, vu0_q *, s32);

/* Dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b)
{
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The way from one point to another. */
static __inline__ vu0_q difference(vu0_q from, vu0_q to)
{
    return vu0_sub_xyz(to, from);
}

/* The turret's guns: its animations, and while a fire button is held a shot at the target, from the two barrels in turn.
 * A target behind the barrel is not aimed at: the shot then goes along f270.
 * The do { } while (0) round the choice of f270 is needed: it keeps the vector of ones of the dot product and the one of
 * the second resize apart in the first cse pass, so that the disc's copy (vmove vf5,vf4) comes out. Plain wording gives one register. */
void vehicle_update_barrels(Moby *moby)
{
    Vars *vars = moby->vars;
    Hero *hero = vars->seat->hero;
    vu0_q barrel[4], way;
    f32 speed;
    vu0_q *rest;

    if ((hero->pad->pressed & 0xA8) && vars->timer == 0) {
        moby_set_anim(moby, vars->side, 6, 2.0f);
    } else if (hero->pad->held & 0xA8) {
        if (vars->timer == 6 && moby->anim_id != (vars->side ^ 1)) {
            moby_set_anim(moby, vars->side ^ 1, 4, 4.0f);
        }
    } else if (moby->anim_flags & 2) {
        moby_set_anim_frame_pal(moby, 2, 0.0f);
    }
    if (timer_tick_pal(&vars->timer) == 0) {
        return;
    }
    if ((hero->pad->held & 0xA8) == 0) {
        return;
    }
    speed = 1.5000001f;
    moby_joint_world_matrix_pal(moby, vars->side + 2, barrel);
    way = difference(barrel[3], vars->aim);
    if (dot(way, barrel[0]) > 0.0f) {
        way = vu0_resize_at_slot(&way, speed);
    } else {
        do {
            rest = &vars->f270;
        } while (0);
        way = vu0_resize_at_slot(rest, speed);
    }
    rumble_start_id(0x1B, hero->pad);
    shot_net_note_fired(hero, 0xB, vars->side, 0, &way, 1);
    vars->timer = 7;
    vars->side ^= 1;
}

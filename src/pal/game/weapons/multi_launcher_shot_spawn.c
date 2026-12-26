/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Moby Moby;
typedef struct MultiLauncherShotVars MultiLauncherShotVars;

struct Moby {
    s32 f0;
    u8 pad4[0x10 - 4];
    vu0_q pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 f31;
    u16 f32;
    u16 mode_flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0x90 - 0x74];
    s32 owner;
    u8 pad94[0xAC - 0x94];
    MultiLauncherShotVars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    s16 cls;
    u8 padBE[2];
    vu0_q basis[3];
};

typedef struct {
    s32 id;
    u8 pad4[0x5B0 - 4];
    vu0_q up;
    u8 pad5C0[0x266D - 0x5C0];
    u8 remote;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 player_index;
    s32 team;
} Hero;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x40];
} ShotTrail;

typedef struct {
    s32 f[4];
} Style;

struct MultiLauncherShotVars {
    vu0_q f0;
    vu0_q f10;
    u8 pad20[0x48 - 0x20];
    f32 speed;
    f32 f4C;
    f32 f50;
    s16 time;
    u8 f56;
    u8 f57;
    f32 f58;
    s32 slot;
    vu0_q direction;
    vu0_q f70;
    vu0_q f80;
    s32 path_slot;
    u8 pad94[4];
    Hero *owner;
    f32 f9C;
    f32 lock_range_squared;
    s32 fA4;
    s32 fA8;
    u8 padAC[4];
    vu0_q points[0x20];
    ShotTrail trail;
    u8 f300[0x20];
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

typedef struct {
    u32 value;
} Counter;

Counter multi_launcher_shot_slot_counter = {0};
extern s32 D_0021EEA8[1];
extern Hero *hero_list[];
extern Hit coll_hit;
extern vu0_q coll_hit_point[];
extern vu0_q D_L01_0039C540[][4];
extern u8 D_00221388;
extern Style multi_launcher_shot_trail_style[];

extern Moby *moby_spawn_pal(s32, s32);
extern f32 weapon_get_shot_speed(s32);
extern void multi_launcher_pending_shot_clear(s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, void *);
extern void player_mobys_clear_collision(void);
extern void func_00474368(Moby *, s32, s32);
extern void multi_launcher_shot_get_tail_point(Moby *, vu0_q *);
extern void moby_update_bounds(Moby *);
extern s32 projectile_path_alloc(Moby *, vu0_q *, void *, f32, f32, f32);
extern void func_004534E0(void *, vu0_q, ShotTrail *, Style *, vu0_q *, s32, u8 *);

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The dot product of the xyz parts. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The team of the player's vehicle or partner, -1 for none. */
static __inline__ s32 team_of(Hero *hero) {
    s32 id = hero->player_index;

    if (id >= 0) {
        id = hero_list[id] != 0 ? hero_list[id]->team : -1;
    } else {
        id = -1;
    }
    return id;
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->cls == 0x186D || m->cls == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is in the given state. */
static __inline__ s32 in_state(Moby *m, s32 state) {
    return m->state == state;
}

/* Tests the line between two points for a team and wakes a pod that it hits. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mode, Moby *ignore, void *record, s32 team) {
    s32 hit;

    player_mobys_restore_collision_except(team);
    hit = coll_test_line(from, to, mode, ignore, record);
    if (hit != 0) {
        if (is_pod(coll_hit.moby) && in_state(coll_hit.moby, 3)) {
            func_00474368(coll_hit.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Tests the line between two points for a player, past its own object. */
static __inline__ s32 trace_for(Hero *hero, vu0_q *from, vu0_q *to) {
    Moby *ignore = hero->moby;

    return trace(from, to, 0, ignore, 0, team_of(hero));
}

/* Fires a shot from pos along front and returns it; it keeps two more vectors, its player and the square of the lock
 * range, flies level where the ground has a direction of its own, and leaves a trail. */
Moby *multi_launcher_shot_spawn(Moby *launcher, vu0_q *pos, vu0_q front, vu0_q a, vu0_q b, Hero *hero, s32 id, f32 lock) {
    Moby *shot;
    MultiLauncherShotVars *vars;
    f32 speed;
    vu0_q start;

    if (hero == 0 || (shot = moby_spawn_pal(0x26C3, 0x320)) == 0) {
        return 0;
    }
    shot->f30 = 0xFF;
    shot->f32 = 0xFF;
    shot->f31 = 1;
    shot->mode_flags |= 0x100;
    shot->state = 0;
    shot->parent = launcher;
    vars = shot->vars;
    if (multi_launcher_shot_slot_counter.value >= 0x31) {
        multi_launcher_shot_slot_counter.value = 0;
    }
    vars->slot = multi_launcher_shot_slot_counter.value;
    multi_launcher_shot_slot_counter.value = (s32)(multi_launcher_shot_slot_counter.value + 1) % 0x30;
    vars->owner = hero;
    shot->owner = hero->id;
    speed = weapon_get_shot_speed(10);
    vars->fA8 = -1;
    vars->fA4 = -1;
    qzero_r(&vars->f70);
    if (hero->remote != 0) {
        multi_launcher_pending_shot_clear(id);
    }
    vars->f0 = a;
    vars->f10 = b;
    shot->pos = *pos;
    {
        vu0_q *m = shot->basis;
        vu0_q unit = unit_of(vu0_cross_xyz(front, hero->up, front));

        m[0] = front;
        m[1] = unit;
        m[2] = vu0_cross_xyz(unit, front, unit);
    }
    ((f32 *)&shot->basis[0])[3] = 0.0f;
    ((f32 *)&shot->basis[1])[3] = 0.0f;
    ((f32 *)&shot->basis[2])[3] = 0.0f;
    vars->lock_range_squared = lock * lock;
    vars->f4C = rand_range_pal(2.0f, 5.0f);
    vars->f50 = rand_range_signed_pal(6.0f, 10.0f);
    vars->speed = speed;
    vars->f58 = rand_angle_pal();
    vars->f57 = 1;
    vars->f56 = 1;
    vars->f9C = 3.0f;
    if (hero->remote != 0) {
        vars->f9C = 1.0f;
    }
    vars->direction = shot->basis[0];
    vars->f80 = 0;
    if (D_0021EEA8[0] != 0) {
        vu0_q up = gravity_get_direction(shot->pos, 1);

        up = vu0_scale_xyz(up, vu0_float_x(dot(up, vars->direction)));
        vars->direction = vu0_sub_xyz(vars->direction, up);
    }
    vars->time = 30;
    start = launcher->pos;
    start = vu0_copy_z(start, *pos);
    if (trace_for(hero, &start, pos)) {
        func_00474368(shot, 2, -1);
        shot->pos = coll_hit_point[0];
    }
    multi_launcher_shot_get_tail_point(shot, D_L01_0039C540[vars->slot]);
    moby_update_bounds(shot);
    shot->scale *= 2.5f;
    vars->path_slot = projectile_path_alloc(shot, 0, 0, 1.0f, 1.0f, 1.0f);
    func_004534E0(&D_00221388, shot->pos, &vars->trail, multi_launcher_shot_trail_style, vars->points, 0x20, vars->f300);
    return shot;
}

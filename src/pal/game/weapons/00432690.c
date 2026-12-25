/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Moby Moby;
typedef struct Vars Vars;

struct Moby {
    s32 f0;
    u8 pad4[0x10 - 4];
    vu0_q pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 f31;
    u16 f32;
    u16 f34;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0x90 - 0x74];
    s32 f90;
    u8 pad94[0xAC - 0x94];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    s16 cls;
    u8 padBE[2];
    vu0_q basis[3];
};

typedef struct {
    s32 f0;
    u8 pad4[0x5B0 - 4];
    vu0_q up;
    u8 pad5C0[0x266D - 0x5C0];
    u8 remote;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 f2F10;
    s32 team;
} Hero;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x40];
} Trail;

typedef struct {
    s32 f[4];
} Style;

struct Vars {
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
    s32 f90;
    u8 pad94[4];
    Hero *owner;
    f32 f9C;
    f32 fA0;
    s32 fA4;
    s32 fA8;
    u8 padAC[4];
    vu0_q points[0x20];
    Trail trail;
    u8 f300[0x20];
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

typedef struct {
    u32 value;
} Counter;

Counter D_0021E9C0 = {0};
extern s32 D_0021EEA8[1];
extern Hero *hero_list[];
extern Hit D_00239840;
extern vu0_q D_00239860[];
extern vu0_q D_L01_0039C540[][4];
extern u8 D_00221388;
extern Style D_003CEF30[];

extern Moby *func_0046C1F0(s32, s32);
extern f32 func_00549AB8(s32);
extern void func_00432630(s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472F70(void);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern void func_004EF038(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, void *);
extern void func_004EF188(void);
extern void func_00474368(Moby *, s32, s32);
extern void func_00432B20(Moby *, vu0_q *);
extern void moby_update_bounds(Moby *);
extern s32 func_004EB6F0(Moby *, vu0_q *, void *, f32, f32, f32);
extern void func_004534E0(void *, vu0_q, Trail *, Style *, vu0_q *, s32, u8 *);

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
    s32 id = hero->f2F10;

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

    func_004EF038(team);
    hit = coll_test_line(from, to, mode, ignore, record);
    if (hit != 0) {
        if (is_pod(D_00239840.moby) && in_state(D_00239840.moby, 3)) {
            func_00474368(D_00239840.moby, 4, -1);
        }
    }
    func_004EF188();
    return hit;
}

/* Tests the line between two points for a player, past its own object. */
static __inline__ s32 trace_for(Hero *hero, vu0_q *from, vu0_q *to) {
    Moby *ignore = hero->moby;

    return trace(from, to, 0, ignore, 0, team_of(hero));
}

/* Fires a shot from pos along front and returns it; it keeps two more vectors, its player and the square of the lock
 * range, flies level where the ground has a direction of its own, and leaves a trail. */
Moby *func_00432690(Moby *launcher, vu0_q *pos, vu0_q front, vu0_q a, vu0_q b, Hero *hero, s32 id, f32 lock) {
    Moby *shot;
    Vars *vars;
    f32 speed;
    vu0_q start;

    if (hero == 0 || (shot = func_0046C1F0(0x26C3, 0x320)) == 0) {
        return 0;
    }
    shot->f30 = 0xFF;
    shot->f32 = 0xFF;
    shot->f31 = 1;
    shot->f34 |= 0x100;
    shot->state = 0;
    shot->parent = launcher;
    vars = shot->vars;
    if (D_0021E9C0.value >= 0x31) {
        D_0021E9C0.value = 0;
    }
    vars->slot = D_0021E9C0.value;
    D_0021E9C0.value = (s32)(D_0021E9C0.value + 1) % 0x30;
    vars->owner = hero;
    shot->f90 = hero->f0;
    speed = func_00549AB8(10);
    vars->fA8 = -1;
    vars->fA4 = -1;
    qzero_r(&vars->f70);
    if (hero->remote != 0) {
        func_00432630(id);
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
    vars->fA0 = lock * lock;
    vars->f4C = func_00472EB8(2.0f, 5.0f);
    vars->f50 = func_00472F10(6.0f, 10.0f);
    vars->speed = speed;
    vars->f58 = func_00472F70();
    vars->f57 = 1;
    vars->f56 = 1;
    vars->f9C = 3.0f;
    if (hero->remote != 0) {
        vars->f9C = 1.0f;
    }
    vars->direction = shot->basis[0];
    vars->f80 = 0;
    if (D_0021EEA8[0] != 0) {
        vu0_q up = func_0047B5F8(shot->pos, 1);

        up = vu0_scale_xyz(up, vu0_float_x(dot(up, vars->direction)));
        vars->direction = vu0_sub_xyz(vars->direction, up);
    }
    vars->time = 30;
    start = launcher->pos;
    start = vu0_copy_z(start, *pos);
    if (trace_for(hero, &start, pos)) {
        func_00474368(shot, 2, -1);
        shot->pos = D_00239860[0];
    }
    func_00432B20(shot, D_L01_0039C540[vars->slot]);
    moby_update_bounds(shot);
    shot->scale *= 2.5f;
    vars->f90 = func_004EB6F0(shot, 0, 0, 1.0f, 1.0f, 1.0f);
    func_004534E0(&D_00221388, shot->pos, &vars->trail, D_003CEF30, vars->points, 0x20, vars->f300);
    return shot;
}

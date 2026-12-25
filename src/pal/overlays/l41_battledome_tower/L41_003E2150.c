/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    u8 p30[4];
    f32 f34;
    f32 f38;
    f32 f3C;
    u8 p40[4];
    s32 f44;
    s32 f48;
    f32 f4C;
} Vars;

typedef struct Moby {
    u8 p0[0x10];
    vu0_q pos;
    u8 f20;
    u8 p21[0x70 - 0x21];
    f32 f70;
    u8 p74[0xAC - 0x74];
    Vars *vars;
    u8 pB0[0xB8 - 0xB0];
    struct Moby *owner;
    s16 fBC;
    u8 fBE;
} Moby;

typedef struct {
    vu0_q f0;
    Moby *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    s16 f1A;
    f32 f1C;
    s32 f20[4];
} Damage;

typedef struct {
    u8 p0[0x18];
    Moby *f18;
    u8 p1C[4];
    vu0_q f20;
} Hit;

typedef struct {
    u8 p0[0x20];
    s32 (*f20)(void *);
} Methods;

typedef struct {
    u8 p0[0x14];
    Methods *f14;
} Object;

extern Hit D_L41_0023FA00;
extern s32 D_00222C50;
extern s32 D_00222B9C;

extern f32 func_00472F70(void);
extern u8 *func_00493A18(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_00474B88(Damage *, Moby *, s32, f32, vu0_q);
extern void func_004EF038(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_004EF188(void);
extern void func_00474368(Moby *, s32, s32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern void func_L41_003E2FF0(vu0_q *, s32, s32, f32);
extern void func_L41_003E2A78(void *);
extern void func_0046C6B0(void *);
extern s32 func_0047C6F8(vu0_q, f32, f32 *);
extern Object *func_005123A0(Moby *);
extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void func_L00_0059A528(vu0_q *);

/* The distance from a to b on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(b, a))), saved));
}

/* Whether the tail is more than one step behind the head. */
static __inline__ s32 is_behind(Vars *vars) {
    s32 behind = vars->f4C * 0.020000001f < distance_xy(vars->f10, vars->f0);

    return (u8)behind;
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->f20 != 0xFE && m->f20 != 0xFD && (m->fBC == 0x186D || m->fBC == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is in the given state. */
static __inline__ s32 in_state(Moby *m, s32 state) {
    return m->f20 == state;
}

/* The team of the object that a moby belongs to, -1 for none. */
static __inline__ s32 team_of(Moby *m) {
    s32 team = -1;

    if (m != 0) {
        Object *object = func_005123A0(m);

        if (object != 0) {
            team = object->f14->f20(object);
        }
    }
    return team;
}

/* Tests the line between two points for a team and wakes a pod that it hits. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mode, Moby *ignore, void *record, s32 team) {
    s32 hit;

    func_004EF038(team);
    hit = coll_test_line(from, to, mode, ignore, record);
    if (hit != 0) {
        if (is_pod(D_L41_0023FA00.f18) && in_state(D_L41_0023FA00.f18, 3)) {
            func_00474368(D_L41_0023FA00.f18, 4, -1);
        }
    }
    func_004EF188();
    return hit;
}

/* Updates a bolt: its head moves on every frame until frame 15 and stops at the first thing it meets; then the tail
   catches up, the damage fades from frame 32, and at frame 38 the bolt is removed.
   The second pair of braces round each record lets the later slots of the stack reuse its place. */
void func_L41_003E2150(Moby *bolt) {
    Vars *vars = bolt->vars;
    f32 damage = vars->f3C;
    vu0_q *head;
    vu0_q previous, velocity, step;

    vars->f38 += 1.0f;
    if (vars->f38 > 32.0f) {
        /* One line, because the build pads a division that starts a source line. */
        f32 fade = 6.0f; damage *= 1.0f - (vars->f38 - 32.0f) / fade;
    }
    damage = damage > 1.0f ? damage : 1.0f;
    if (vars->f38 > 2.0f) {
        previous = vars->f10;
    } else {
        previous = vars->f0;
    }
    head = &vars->f10;
    if (func_0047C6F8(vu0_set_w(*head, vu0_w_bits(0x3F000000)), 16.0f, 0) != -1) {
        func_00493A18(head, &D_00222C50, 3, 0x60, vars->f44, (s32)func_00472F70(), bolt->f70 * 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    }
    if (vars->f38 < 15.0f) {
        vars->f34 += vars->f4C * 0.020000001f;
        vars->f10 = vu0_resize_at(&vars->f20, vars->f34);
        velocity = vu0_resize_at(&vars->f20, 0.080000006f);
        {
            {
                Damage record;
                Moby *source;

                func_00474B88(&record, bolt, 0x801, damage, velocity);
                record.f1A = bolt->fBC;
                vars->f10 = vu0_add_xyz(vars->f0, vars->f10);
                /* A point behind the head, which nothing reads. */
                vu0_resize_at(&vars->f20, -(vars->f4C * 0.020000001f));
                source = bolt->owner;
                if (source == 0) {
                    source = bolt;
                }
                if (trace(&vars->f10, &previous, 0x1000, source, &record, team_of(source))) {
                    Hit *hit = &D_L41_0023FA00;

                    if (hit->f18 != bolt->owner) {
                        s32 is_wall = hit->f18 == 0;
                        vu0_q *point = &hit->f20;

                        vars->f10 = *point;
                        if (!(bolt->fBE & 4)) {
                            func_L41_003E2FF0(point, 0x14, vars->f48, bolt->f70);
                            bolt->fBE |= 4;
                            if (is_wall) {
                                moby_damage_sphere(bolt, *point, 0x801, 0, 0.75f, damage, 1.0f, 1, 0);
                            }
                        }
                        func_0046C6B0(bolt);
                        return;
                    }
                }
            }
        }
        func_00449A28(&D_00222B9C, func_L41_003E2A78, bolt);
    } else if (vars->f38 < 38.0f) {
        if (is_behind(vars)) {
            vars->f34 += vars->f4C * 0.020000001f;
            vars->f10 = vu0_resize_at(&vars->f20, vars->f34);
            velocity = vu0_resize_at(&vars->f20, 0.080000006f);
            {
                {
                    Damage record;
                    Moby *source;

                    func_00474B88(&record, bolt, 0x801, damage, velocity);
                    record.f1A = bolt->fBC;
                    vars->f10 = vu0_add_xyz(vars->f0, vars->f10);
                    /* A point behind the head, which nothing reads. */
                    vu0_resize_at(&vars->f20, -(vars->f4C * 0.020000001f));
                    source = bolt->owner;
                    if (source == 0) {
                        source = bolt;
                    }
                    if (trace(&vars->f10, &previous, 0x1000, source, &record, team_of(source))) {
                        Hit *hit = &D_L41_0023FA00;

                        if (hit->f18 != bolt->owner) {
                            s32 is_wall = hit->f18 == 0;

                            if (hit->f18 == 0 || hit->f18->fBC != 0x1625) {
                                vu0_q *point = &hit->f20;

                                vars->f10 = *point;
                                if (!(bolt->fBE & 4)) {
                                    func_L41_003E2FF0(point, 0x14, vars->f48, bolt->f70);
                                    bolt->fBE |= 4;
                                    if (is_wall) {
                                        moby_damage_sphere(bolt, *point, 0x801, 0, 0.75f, damage, 1.0f, 1, 0);
                                    }
                                }
                                func_0046C6B0(bolt);
                                return;
                            }
                        }
                    }
                    step = vu0_resize_at(&vars->f20, vars->f4C * 2.0f * 0.020000001f);
                    vars->f0 = vu0_add_xyz(vars->f0, step);
                }
            }
            func_00449A28(&D_00222B9C, func_L41_003E2A78, bolt);
        }
    } else {
        func_L00_0059A528(head);
        func_0046C6B0(bolt);
        return;
    }
    bolt->pos = vars->f0;
}

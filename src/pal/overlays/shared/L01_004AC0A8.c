/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    u8 p30[4];
    f32 f34;
    f32 f38;
    f32 f3C;
    u8 p40[4];
    f32 f44;
} Vars;

typedef struct Moby {
    u8 p0[0x10];
    vu0_q pos;
    u8 f20;
    u8 p21[0xAC - 0x21];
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

extern Hit D_L01_00242440;
extern s32 D_L00_00222390;
extern s32 draw_callbacks;

extern f32 func_00472F70(void);
extern u8 *func_00493A18(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_00474B88(Damage *, Moby *, s32, f32, vu0_q);
extern void func_004EF038(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_004EF188(void);
extern void func_00474368(Moby *, s32, s32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern void func_L01_004ACD18(vu0_q *, s32);
extern void func_L01_004AC7D0(void *);
extern void func_0046C6B0(void *);

/* The distance from a to b on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(b, a))), saved));
}

/* Whether the tail is more than one step behind the head. */
static __inline__ s32 is_behind(Vars *vars) {
    s32 behind = vars->f44 < distance_xy(vars->f10, vars->f0);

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

/* Tests the line between two points for a team and wakes a pod that it hits. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mode, Moby *ignore, void *record, s32 team) {
    s32 hit;

    func_004EF038(team);
    hit = coll_test_line(from, to, mode, ignore, record);
    if (hit != 0) {
        if (is_pod(D_L01_00242440.f18) && in_state(D_L01_00242440.f18, 3)) {
            func_00474368(D_L01_00242440.f18, 4, -1);
        }
    }
    func_004EF188();
    return hit;
}

/* Updates a beam: its head moves on every frame until frame 50 and stops at the first thing it meets; then the tail
   catches up, and at frame 180 the beam is removed.
   The second pair of braces round each record lets the later slots of the stack reuse its place. */
void func_L01_004AC0A8(Moby *beam) {
    Vars *vars = beam->vars;
    f32 damage = vars->f3C;
    vu0_q previous, velocity, step;

    vars->f38 += 1.0f;
    if (vars->f38 > 2.0f) {
        previous = vars->f10;
    } else {
        previous = vars->f0;
    }
    func_00493A18(&vars->f10, &D_L00_00222390, 3, 0x60, 0x406080, (s32)func_00472F70(), 168000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (vars->f38 < 50.0f) {
        vars->f34 += vars->f44;
        vars->f10 = vu0_resize_at(&vars->f20, vars->f34);
        velocity = vu0_resize_at(&vars->f20, 0.080000006f);
        {
            {
                Damage record;

                func_00474B88(&record, beam, 0x801, damage, velocity);
                record.f1A = beam->fBC;
                vars->f10 = vu0_add_xyz(vars->f0, vars->f10);
                /* A point behind the head, which nothing reads. */
                vu0_resize_at(&vars->f20, -vars->f44);
                if (trace(&previous, &vars->f10, 0x1000, beam->owner, &record, -1)) {
                    Hit *hit = &D_L01_00242440;

                    if (hit->f18 != beam->owner) {
                        vu0_q *point = &hit->f20;

                        vars->f10 = *point;
                        if (!(beam->fBE & 4)) {
                            func_L01_004ACD18(point, 0x14);
                            beam->fBE |= 4;
                        }
                        func_0046C6B0(beam);
                        return;
                    }
                }
            }
        }
        func_00449A28(&draw_callbacks, func_L01_004AC7D0, beam);
    } else if (vars->f38 >= 50.0f && vars->f38 < 180.0f) {
        if (is_behind(vars)) {
            vars->f34 += vars->f44;
            vars->f10 = vu0_resize_at(&vars->f20, vars->f34);
            velocity = vu0_resize_at(&vars->f20, 0.080000006f);
            {
                {
                    Damage record;

                    func_00474B88(&record, beam, 0x801, damage, velocity);
                    record.f1A = beam->fBC;
                    vars->f10 = vu0_add_xyz(vars->f0, vars->f10);
                    /* A point behind the head, which nothing reads. */
                    vu0_resize_at(&vars->f20, -vars->f44);
                    if (trace(&previous, &vars->f10, 0x1000, beam, &record, -1)) {
                        Hit *hit = &D_L01_00242440;

                        if (hit->f18 != beam->owner) {
                            vu0_q *point = &hit->f20;

                            vars->f10 = *point;
                            if (!(beam->fBE & 4)) {
                                func_L01_004ACD18(point, 0x14);
                                beam->fBE |= 4;
                            }
                            func_0046C6B0(beam);
                            return;
                        }
                    }
                    step = vu0_resize_at(&vars->f20, vars->f44);
                    vars->f0 = vu0_add_xyz(vars->f0, step);
                }
            }
            func_00449A28(&draw_callbacks, func_L01_004AC7D0, beam);
        }
    } else {
        func_L01_004ACD18(&vars->f10, 0x14);
        func_0046C6B0(beam);
    }
}

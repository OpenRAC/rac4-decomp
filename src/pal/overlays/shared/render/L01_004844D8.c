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
    u8 p40[0xC];
    s32 f4C;
    s32 f50;
    u8 p54[4];
    s32 f58;
} Vars;

typedef struct Moby {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0xAC - 0x20];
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
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_00449A28(void *, void (*)(void *), void *);
extern void func_L01_00484FE8(vu0_q *, s32, s32);
extern void func_L01_00484AB0(void *);
extern void func_L01_004850D0(vu0_q *);
extern void func_0046C6B0(void *);

/* The distance from a to b on the ground plane. */
static inline f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(b, a))), saved));
}

/* Updates a pulse: its head speeds up every frame and stops at the first thing it meets; from frame 15 the tail
   catches up, the damage fades from frame 84, and at frame 90 it is removed.
   The second pair of braces round each record lets the later slots of the stack reuse its place. */
void func_L01_004844D8(Moby *pulse) {
    Vars *vars = pulse->vars;
    f32 damage = vars->f3C;
    vu0_q previous, velocity, step;
    vu0_q *head;

    vars->f38 += 1.0f;
    if (vars->f38 > 84.0f) {
        damage *= 1.0f - (vars->f38 - 84.0f) / 6.0f;
    }
    if (vars->f38 > 2.0f) {
        previous = vars->f10;
    } else {
        previous = vars->f0;
    }
    head = &vars->f10;
    func_00493A18(head, &D_L00_00222390, 3, 0x60, vars->f50, (s32)func_00472F70(), 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (vars->f38 < 15.0f) {
        vars->f34 += 0.40000004f;
        vars->f10 = vu0_resize_at(&vars->f20, vars->f34);
        velocity = vu0_resize_at(&vars->f20, 0.080000006f);
        /* Two nested blocks, as an inline with a block of its own gives: with one, the disc's stack slots do not come out. */
        {
            {
                Damage record;

                func_00474B88(&record, pulse, vars->f58, damage, velocity);
                record.f1A = pulse->fBC;
                vars->f10 = vu0_add_xyz(vars->f0, vars->f10);
                /* A point behind the head, which nothing reads. */
                vu0_resize_at(&vars->f20, -0.40000004f);
                if (coll_test_line(&vars->f10, &previous, 0x1000, pulse->owner, &record)) {
                    Hit *hit = &D_L01_00242440;

                    if (hit->f18 != pulse->owner && (hit->f18 == 0 || hit->f18->fBC != 0x1C7F)) {
                        vu0_q *point = &hit->f20;

                        vars->f10 = *point;
                        if (!(pulse->fBE & 4)) {
                            func_L01_00484FE8(point, 0x14, vars->f4C);
                            pulse->fBE |= 4;
                        }
                        func_0046C6B0(pulse);
                        return;
                    }
                }
                step = vu0_resize_at(&vars->f20, 0.40000004f);
                vars->f0 = vu0_add_xyz(vars->f0, step);
            }
        }
        func_00449A28(&draw_callbacks, func_L01_00484AB0, pulse);
    } else if (vars->f38 < 90.0f) {
        if (0.40000004f < distance_xy(vars->f10, vars->f0)) {
            vars->f34 += 0.40000004f;
            vars->f10 = vu0_resize_at(&vars->f20, vars->f34);
            velocity = vu0_resize_at(&vars->f20, 0.080000006f);
            {
                {
                    Damage record;

                    func_00474B88(&record, pulse, vars->f58, damage, velocity);
                    record.f1A = pulse->fBC;
                    vars->f10 = vu0_add_xyz(vars->f0, vars->f10);
                    /* A point behind the head, which nothing reads. */
                    vu0_resize_at(&vars->f20, -0.40000004f);
                    if (coll_test_line(&vars->f10, &previous, 0x1000, pulse, &record)) {
                        Hit *hit = &D_L01_00242440;

                        if (hit->f18 != pulse->owner && (hit->f18 == 0 || hit->f18->fBC != 0x1625)) {
                            vu0_q *point = &hit->f20;

                            vars->f10 = *point;
                            if (!(pulse->fBE & 4)) {
                                func_L01_00484FE8(point, 0x14, vars->f4C);
                                pulse->fBE |= 4;
                            }
                            func_0046C6B0(pulse);
                            return;
                        }
                    }
                    step = vu0_resize_at(&vars->f20, 1.0000001f);
                    vars->f0 = vu0_add_xyz(vars->f0, step);
                }
            }
            func_00449A28(&draw_callbacks, func_L01_00484AB0, pulse);
        }
    } else {
        func_L01_004850D0(head);
        func_0046C6B0(pulse);
    }
}

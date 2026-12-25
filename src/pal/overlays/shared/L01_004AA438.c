/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"

/* One of the sequences a class of mobys can play. */
typedef struct {
    u8 pad00[0x10];
    u8 frames;
} Sequence;

/* What all mobys of one class share. */
typedef struct {
    u8 pad00[0x48];
    Sequence *sequences[1];
} Class;

/* An object of the level. */
typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *cls;
    u8 pad28[0x48 - 0x28];
    f32 rate;
    u8 pad4C[8];
    u8 sequence;
    u8 pad55[0xAC - 0x55];
    void *vars;
} Moby;

/* A bolt in flight, kept as a moby too. */
typedef struct {
    u8 pad00[0xB8];
    Moby *owner;
} Shot;

/* The data of the object that carries the gun: f310 is the point it aims at, f674 the weapon,
 * f677 the shots left, f67A whether it has fired and f6E0 the point a throw goes to. */
typedef struct {
    u8 pad000[0x310];
    vu0_q aim_point;
    u8 pad320[0x674 - 0x320];
    u8 weapon;
    u8 pad675[2];
    u8 shots_left;
    u8 pad678[2];
    u8 has_fired;
    u8 pad67B[0x6A2 - 0x67B];
    s16 wait_frames;
    u8 pad6A4[0x6C4 - 0x6A4];
    s32 f6C4;
    u8 pad6C8[0x6E0 - 0x6C8];
    vu0_q throw_point;
} Vars;

/* A vector that is handed on by address. */
typedef struct {
    vu0_q q;
} Vector;

typedef struct Player Player;

/* Random numbers, the rise of a throw and the difficulty, all in the main program. */
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern f32 func_004756F8(vu0_q, vu0_q, f32 *, f32, f32);
extern u8 func_0047DBB0(s32);
extern s32 func_004E2F98(s32, s32, Moby *, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);

/* A spark, and what the player feels of it. */
extern void func_L00_0060C1A0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern void func_L00_006D5840(Player *);

/* A bolt, three of its settings, a fourth one, and the flash at the muzzle. */
extern Shot *func_L01_00429658(vu0_q *, vu0_q *, f32, f32, Moby *, s32, s32 *, s32, u32);
extern void func_L01_00429818(Shot *, s32);
extern void func_L01_00429858(Shot *, s32);
extern void func_L01_00429868(Shot *, s32);
extern void func_L01_00429878(Shot *, s32);
extern void func_L01_004425F0(Moby *, vu0_q, f32, f32, vu0_q *, s32, u32, u32, f32);

/* The two ways to throw, the muzzle, the damage and a streak of light. */
extern Moby *func_L01_00497380(Moby *, vu0_q *, vu0_q *, vu0_q *, f32);
extern void func_L01_0049D2F8(Moby *, vu0_q, vu0_q);
extern vu0_q func_L01_004AA338(Moby *, s32);
extern f32 func_L01_005A9260(s32);
extern void func_L01_005C7A80(vu0_q *, vu0_q *);

extern Player *current_hero;
extern s32 D_00223220;

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_dot_xyz(d, d), saved));
}

/* The way from one point to another. */
static __inline__ vu0_q between(const vu0_q *to, const vu0_q *from) {
    return vu0_sub_xyz(*to, *from);
}

/* The vector at an address. */
static __inline__ vu0_q quad_at(const vu0_q *v) {
    return *v;
}

/* Sets the z of a direction, held below a limit. */
static __inline__ void set_rise(vu0_q *way, f32 rise, f32 limit) {
    *way = vu0_set_z(*way, vu0_float_x(fmin_asm(rise, limit)));
}

/* What the gun does at an event of its animation:
 *
 *   0  gets it ready; the heavy gun (f674 is 7) then waits 100 frames
 *   2  lets one shot go, as long as there are any left:
 *      7  a straight bolt at the point aimed at
 *      2  a bolt that is scattered with the distance
 *      5  a grenade or a throw, with a spray of sparks
 *
 * The rate of the animation is set from its length for weapon 2. Returns 1. */
s32 func_L01_004AA438(Moby *moby, s32 event) {
    Vars *vars = moby->vars;

    if (vars->weapon == 2) {
        f32 seconds = moby->cls->sequences[moby->sequence]->frames / 30.0f;
        f32 pace = 1.0f / seconds;

        moby->rate = 3.0f / pace;
    }
    if (event == 0) {
        vars->has_fired = 0;

        if (vars->weapon == 7) {
            vars->wait_frames = 100;
        }
    } else if (event == 2) {
        if (vars->shots_left != 0) {
            vars->shots_left--;

            if (vars->weapon == 6) {
                return 1;
            }

            if (vars->weapon == 7) {
                vu0_q from;
                Vector dir;
                s32 mask;
                Shot *shot;

                from = func_L01_004AA338(moby, 0);
                dir.q = vu0_resize_copy(between(&vars->aim_point, &from), 2.0000002f);

                mask = 0x80000000;
                shot = func_L01_00429658(&from, &dir.q, 10.0f, func_L01_005A9260(2), moby, 1,
                    &mask, 0, 0xFFFFFFFF);

                if (shot != 0) {
                    func_L01_00429818(shot, 0);
                    func_L01_00429868(shot, 0x800);
                    func_L01_00429858(shot, 75);
                    func_L01_004425F0(moby, from, 0.4f, 0.8f, 0, -1, 0x800040FF, 0x80808080, 1.0f);
                    shot->owner = moby;
                }
            } else if (vars->weapon == 2) {
                vu0_q from;
                Vector dir;
                s32 mask;
                vu0_q aim;
                Shot *shot;

                from = func_L01_004AA338(moby, 0);
                aim = quad_at(&vars->aim_point);
                aim = vu0_add_xyz(aim, func_004FF8C0(&D_00223220, distance(aim, from) * 0.05f,
                    func_00472F70(), func_00472F70()));
                dir.q = vu0_resize_copy(vu0_sub_xyz(aim, from), 1.0000001f);

                mask = 0x80000000;
                shot = func_L01_00429658(&from, &dir.q, 3.0f, func_L01_005A9260(1), moby, 1, &mask,
                    0, 0xFFFFFFFF);

                if (shot != 0) {
                    func_L01_00429818(shot, 5);
                    func_L01_00429868(shot, 0xA00);
                    func_L01_00429858(shot, 75);
                    if (moby->state == 8) {
                        func_L01_00429878(shot, vars->f6C4);
                    }
                    func_L01_004425F0(moby, from, 0.4f, 0.8f, 0, -1, 0x84804020, 0x84804020, 1.0f);
                    shot->owner = moby;
                }
            } else if (vars->weapon == 5) {
                Vector dir;
                vu0_q from;
                Vector target;
                f32 rise;
                s32 i;

                from = func_L01_004AA338(moby, 0);
                target.q = quad_at(&vars->throw_point);
                dir.q = vu0_resize_copy(vu0_sub_xyz(target.q, moby->position), 0.20000002f);

                /* How steeply it has to rise to reach the point, but no steeper than the limit. */
                rise = func_004756F8(from, target.q, 0, 0.20000002f, -0.006f);
                set_rise(&dir.q, rise, 0.20000002f);

                if (func_0047DBB0(5)) {
                    func_L01_0049D2F8(moby, from, dir.q);
                } else if (func_0047DBB0(4)) {
                    func_L01_00497380(moby, &from, &target.q, &dir.q, 0.006f);
                    func_004E2F98(0, 0, moby, 0x208F);
                }

                func_L00_006D5840(current_hero);

                for (i = 0; i < 32; i++) {
                    Vector speed;
                    Vector drag;
                    Vector end;
                    f32 part;

                    speed.q = func_004FF8C0(&D_00223220, 0.040000003f, func_00472F70(),
                        func_00472F70());
                    speed.q = vu0_add_xyz(speed.q, vu0_scale_xyz(dir.q, vu0_const_x(0x3E4CCCCD)));

                    part = func_00472EB8(0.25f, 0.35f);
                    speed.q = vu0_set_w(speed.q, vu0_w_float(part));

                    drag.q = vu0_scale_xyz(speed.q, vu0_const_x(0x3E800000));
                    drag.q = vu0_add_z(drag.q, vu0_const_x(0x3D23D70B));
                    drag.q = vu0_set_w(drag.q, vu0_w_bits(0x3F000000));

                    part = func_00472EB8(0.25f, 0.45f);
                    end.q = vu0_add_xyz(speed.q, vu0_scale_xyz(dir.q, vu0_float_x(part)));

                    func_L00_0060C1A0(&from, &speed.q, &drag.q, 0x80505860, 0x40A0C0C0,
                        (func_00472E70(4, 8) * 5 + 2) / 6, (func_00472E70(20, 40) * 5 + 2) / 6,
                        (func_00472E70(20, 40) * 5 + 2) / 6, 23);
                    func_L01_005C7A80(&from, &end.q);
                }
                vars->has_fired = 1;
            }
        }
    }
    return 1;
}

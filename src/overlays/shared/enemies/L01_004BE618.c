/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[8];
    f32 f8;
} Reach;

typedef struct {
    u8 pad00[0x324];
    Reach *f324;
} Vehicle;

typedef struct {
    u32 f0;
    u8 pad04[0x2EF4 - 0x4];
    Vehicle *f2EF4;
} Player;

typedef struct {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0xD8 - 0x8];
    f32 fD8;
    f32 fDC;
} Motion;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x60];
    Moby *f60;
    u8 pad064[0x123 - 0x64];
    u8 f123;
    u8 pad124[0x140 - 0x124];
    Moby *f140;
    u8 pad144[0x1C0 - 0x144];
    f32 f1C0;
    u8 pad1C4[0x320 - 0x1C4];
    u8 *f320;
    u8 pad324[0x35C - 0x324];
    f32 f35C;
    u8 pad360[0x38F - 0x360];
    u8 f38F;
    u8 pad390[0x3E0 - 0x390];
    u8 f3E0[0x3C];
    u16 f41C;
    u8 pad41E[0x470 - 0x41E];
    s32 f470;
    u8 pad474[0x490 - 0x474];
    f32 f490;
    f32 f494;
    f32 f498;
    s32 f49C;
    s16 f4A0;
    s16 f4A2;
    s16 f4A4;
    s32 f4A8;
    u8 pad4AC[4];
    s32 f4B0;
    u8 pad4B4[4];
    f32 f4B8;
    u8 pad4BC[2];
    u8 f4BE;
    u8 f4BF;
    u8 pad4C0[8];
    s32 f4C8;
    s32 f4CC;
    u8 pad4D0[4];
    s32 f4D4;
    u8 pad4D8[8];
    vu0_q f4E0;
    vu0_q f4F0;
    vu0_q f500;
    u8 pad510[8];
    f32 f518;
} State;

struct Moby {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x34 - 0x21];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    u8 f68;
    u8 pad69[0xAC - 0x69];
    State *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 fBE;
    u8 padBF;
    vu0_q fC0;
    u8 padD0[0x20];
    Vec fF0;
};

typedef struct {
    u8 pad000[0x5C];
    u8 *f5C;
    u8 pad060[0x88 - 0x60];
    u8 *f88;
    u8 pad08C[0x1A4 - 0x8C];
    u8 *f1A4;
} Textures;

typedef struct {
    f32 f0, f4, f8, fC;
    u8 f10[16];
    f32 f20[5];
    s32 f34;
    s32 f38;
    u8 f3C[4];
    s16 f40[4];
    u8 f48;
    u8 f49;
} __attribute__((aligned(16))) Light;

extern u32 D_00220628;
extern s32 D_00220620;
extern u8 D_00222B20[8];
extern Moby *moby_array;
extern vu0_q cameras[];
extern Textures D_00298958;

extern s32 timer_tick_short(s16 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_angle(void);
extern void func_00472798(vu0_q *, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, void *, f32, f32);
extern Motion *func_004765F0(void *);
extern void func_00480EC8(void *, vu0_q, f32);
extern s32 func_00480F40(void *);
extern s32 moby_start_action(void *, s32, void *, s32, s32, s32, f32);
extern u8 func_00483368(void *);
extern u8 func_004887D8(void *, s32);
extern s32 func_0048EB48(u16);
extern s32 func_00510CA8(void *);
extern Player *func_005112C8(void *);
extern void func_0046C1D8(void *, s32 *, s32 *);
extern Moby *moby_spawn_debris(void *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);
extern u8 *func_004149F0(void *, vu0_q *, s32, vu0_q *);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_L01_004C0500(Moby *);
extern s32 func_L01_004C0838(Moby *);
extern void func_L01_004C09C0(Moby *);
extern s32 func_L01_004C0B70(Moby *);
extern void func_L01_004C0F00(Moby *);
extern void func_L01_004C1108(Moby *, u8);
extern s32 func_L01_004C11A8(Moby *);
extern s32 func_L01_004C1260(Moby *, s32);
extern void func_L01_004C1350(void);
extern void func_L01_004C17F0(void);
extern void func_L01_004C1828(void);
extern void func_L01_004C19B0(void);
extern void func_L01_004C1A58(void);
extern void func_L01_004C1D28(void);
extern void func_L01_004C1E30(void);
extern void func_L01_004C1FE8(void);
extern void func_L01_004C2178(void);
extern s32 func_L01_00550790(void *, void *, void *, void *, s32, s32, s32);
extern void *func_L01_0055B180(void *, void *, void *, u32, u32, u32, u32, u32, u32, u32);
extern s32 func_L01_0056CCC8(u8 *, void *, s32);
extern void func_L01_005AB0C0(void *, vu0_q, f32, f32);
extern s32 func_L01_005AB670(void *, s32, f32);
extern s32 func_L01_005B4EB0(void *, void *);
extern s32 func_L01_005B4FE8(void *, s32, s32);
extern u8 *func_L01_005C8910(vu0_q *, s32, s32, f32, f32, s32);
extern f32 path_find_best_point_by_id(void *, void *, void *, s32, f32, s32);

/* Marks the state as begun; true the first time. */
static __inline__ s32 set_once(Moby *moby)
{
    s32 flags = moby->fBE;

    if ((flags ^ 1) & 1) {
        moby->fBE = flags | 1;
        return 1;
    }
    return 0;
}

static __inline__ void set_x(vu0_q *v, f32 x)
{
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static __inline__ void set_y(vu0_q *v, f32 y)
{
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static __inline__ void set_z(vu0_q *v, f32 z)
{
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* The offset of an angle and a length on the ground. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* Points a vector along an angle on the ground, w kept. */
static __inline__ void set_polar(vu0_q *out, f32 angle, f32 length) {
    vu0_q level = at_angle(angle, length);

    *out = vu0_set_xyz(*out, level);
}

static __inline__ f32 distance_xy(vu0_q b, vu0_q a) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

static __inline__ f32 angle_xy(vu0_q to, vu0_q from)
{
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ Player *get_player(void *moby)
{
    Player *player = func_005112C8(moby);

    if (player == 0) {
        return 0;
    }
    return ((player->f0 & D_00220628) >> D_00220620) ? 0 : player;
}

static __inline__ void pick_wander(Moby *moby, State *vars)
{
    func_00472798(&vars->f4F0, -vars->f490, vars->f490);
    vars->f4F0 = vu0_add_xyz(vars->f4F0, vars->f4E0);
    set_z(&vars->f4F0, collision_ground_height(vars->f4F0, 0, moby, 0.5f, 32.0f));
}

static __inline__ void pick_flank(State *vars)
{
    f32 radius = rand_range(8.0f, 13.0f);
    f32 angle = angle_add(vars->f518, rand_range_signed(0.0f, 60.0f) * 0.017453292f);

    set_polar(&vars->f4F0, angle, radius);
    vars->f4F0 = vu0_add_xyz(vars->f4F0, vars->f500);
}

static __inline__ s32 in_reach(Moby *moby, State *vars)
{
    return distance_xy(vars->f500, moby->f10) < get_player(vars->f60)->f2EF4->f324->f8;
}

static __inline__ s32 can_leap(Moby *moby, State *vars)
{
    return (vars->f4BE & 8) && distance_xy(vars->f500, moby->f10) < 15.0f &&
           angle_distance(angle_xy(vars->f500, moby->f10), vars->f1C0) < 0.08726646f;
}

static __inline__ s32 near_goal(Moby *moby, State *vars)
{
    vu0_q scratch[1];

    scratch[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(moby->f10, vars->f4F0)));
    return vu0_read_x(scratch[0]) < vars->f4B8 * vars->f4B8;
}

static __inline__ void flash(Moby *moby)
{
    Light light = {
        0.0f, 0.0f, 1.0f, 0.0f,
        {0, 0, 0xFF, 0, 0x80, 9, 0, 0xFF, 0, 0x80, 0xC, 0, 0x64, 0, 0xD8, 0},
        {20.0f, 20.0f, 20.0f, 0.01f, 0.01f},
        0x46, 0x80000,
        {0xFF, 0, 0, 0},
        {0, 0, 0, 0},
        0, 3
    };

    func_004149F0(&light, &moby->f10, 0, 0);
}

/* Runs one of the trooper's states: wander, flank, charge, attack, follow a path, drop in or blow up. */
void func_L01_004BE618(Moby *moby)
{
    State *pvars = moby->fAC;
    s32 active;
    u8 ready;

    if (func_L01_004C0500(moby)) {
        return;
    }
    if (func_L01_004C0B70(moby)) {
        return;
    }
    active = 1;
    switch (moby->f20) {
    case 1:
    case 15:
        if (func_00483368(moby)) {
            break;
        }
        if (set_once(moby)) {
            pvars->f4A4 = rand_int(15, 60);
            pvars->f4A0 = rand_int(120, 360);
            pick_wander(moby, pvars);
        }
        if (moby->f20 == 1 && func_L01_004C1260(moby, 1)) {
            break;
        }
        if (pvars->f123 == 0) {
            func_00480EC8(moby, pvars->f4F0, pvars->f498 * 0.016666668f);
            if (((func_004765F0(moby)->f4 & 4) && func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f) || pvars->f4A0 == 0) {
                pick_wander(moby, pvars);
            }
        } else if (pvars->f123 != 2) {
            func_00480F40(moby);
        }
        timer_tick_short(&pvars->f4A4);
        timer_tick_short(&pvars->f4A0);
        break;
    case 2:
        if (func_00483368(moby)) {
            break;
        }
        if (set_once(moby)) {
            pvars->f4A4 = rand_int(0, 30);
            pvars->f4A2 = rand_int(100, 400);
            pvars->f4A0 = rand_int(4, 7) * 60.0f;
        }
        if (pvars->f123 == 0 && pvars->f4A0 == 0) {
            moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
            pvars->f4A0 = rand_int(2, 5) * 60.0f;
        }
        if (pvars->f123 == 0 && pvars->f4A2 == 0) {
            moby_set_state(moby, 1, -1);
        }
        if (pvars->f123 != 2) {
            func_00480F40(moby);
        }
        timer_tick_short(&pvars->f4A4);
        timer_tick_short(&pvars->f4A2);
        timer_tick_short(&pvars->f4A0);
        func_L01_004C1260(moby, 1);
        break;
    case 3:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        if (set_once(moby)) {
            pvars->f4A2 = rand_int(100, 400);
            pick_flank(pvars);
        }
        if (!func_L01_004C1260(moby, 0)) {
            pvars->f4A2 = rand_int(100, 400);
        }
        func_00480EC8(moby, pvars->f4F0, pvars->f498 * 0.016666668f);
        if ((func_004765F0(moby)->f4 & 4) || (func_004765F0(moby)->f4 & 0x200) ||
            angle_distance(pvars->f518, angle_xy(pvars->f4F0, pvars->f500)) > 1.0471976f) {
            pick_flank(pvars);
        }
        if (angle_distance(pvars->f518, angle_xy(moby->f10, pvars->f500)) < 1.0471976f &&
            func_L01_0056CCC8(pvars->f320, moby, 0)) {
            if (distance_xy(pvars->f500, moby->f10) < 14.0f) {
                moby_set_state(moby, 5, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (func_00483368(moby)) {
            moby_set_state(moby, 5, -1);
            break;
        }
        active = 0;
        if (set_once(moby)) {
            pvars->f4A2 = rand_int(100, 400);
            pvars->f4D4 = rand_int(140, 320);
            pvars->f498 = rand_range(8.7f, 9.3f);
            func_L01_005B4FE8(moby, 3, 1);
            if ((pvars->f4BE & 4) && pvars->f4BF == 0 && (pvars->f49C & 0x1F)) {
                moby_start_action(moby, 6, func_L01_004C1D28, 1, 1, 0, 0.0f);
            }
        }
        if (pvars->f123 == 0) {
            if (!func_L01_004C1260(moby, 0)) {
                pvars->f4A2 = rand_int(100, 400);
            }
            if (pvars->f60) {
                func_L01_005B4EB0(moby, pvars->f60);
            }
            if (distance_xy(pvars->f500, moby->f10) < 8.0f) {
                func_L01_005AB0C0(moby, pvars->f500, pvars->f494 * 0.017453292f, pvars->f498 * 0.016666668f);
            } else {
                func_00480EC8(moby, pvars->f500, pvars->f498 * 0.016666668f);
            }
            if (pvars->f60 && fabs_asm(vec_z(pvars->f500) - vec_z(moby->f10)) < 2.0f) {
                if ((pvars->f4BE & 1) && (pvars->f140 == pvars->f60 || distance_xy(pvars->f500, moby->f10) < 2.5f)) {
                    moby_start_action(moby, 0xB, func_L01_004C2178, 0, 0, 0, 0.0f);
                } else if ((pvars->f4BE & 2) && (pvars->f140 == pvars->f60 || distance_xy(pvars->f500, moby->f10) < 2.5f)) {
                    moby_start_action(moby, 3, func_L01_004C1828, 0, 0, 0, 0.0f);
                } else if ((pvars->f4BE & 2) && func_00510CA8(pvars->f60) && get_player(pvars->f60)->f2EF4 &&
                           get_player(pvars->f60)->f2EF4->f324 && (u8)in_reach(moby, pvars)) {
                    moby_start_action(moby, 3, func_L01_004C1828, 0, 0, 0, 0.0f);
                } else if ((u8)can_leap(moby, pvars)) {
                    moby_start_action(moby, 0xA, func_L01_004C1FE8, 0, 0, 0, 0.0f);
                } else if ((ready = (pvars->f4BE & 4) && distance_xy(pvars->f500, moby->f10) < 12.0f && pvars->f4C8 != 0)) {
                    moby_start_action(moby, 7, func_L01_004C1E30, 1, 0, 0, 0.0f);
                }
            }
        } else if (pvars->f123 != 2 && pvars->f123 != 0xA && pvars->f123 != 0xB) {
            func_00480F40(moby);
        }
        break;
    case 5:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        if (set_once(moby)) {
            pvars->f4A2 = rand_int(100, 400);
            pvars->f4D4 = rand_int(140, 320);
            func_L01_005B4FE8(moby, 3, 0);
            pvars->f498 = rand_range(1.7f, 1.7f);
        }
        if (pvars->f123 == 0) {
            if (!func_L01_004C1260(moby, 0)) {
                pvars->f4A2 = rand_int(100, 400);
            }
            if (pvars->f60) {
                func_L01_005B4EB0(moby, pvars->f60);
            }
            if (distance_xy(pvars->f500, moby->f10) < 8.0f) {
                func_L01_005AB0C0(moby, pvars->f500, pvars->f494 * 0.017453292f, pvars->f498 * 0.016666668f);
            } else {
                func_00480EC8(moby, pvars->f500, pvars->f498 * 0.016666668f);
            }
            if (pvars->f60 && fabs_asm(vec_z(pvars->f500) - vec_z(moby->f10)) < 2.0f &&
                (pvars->f140 == pvars->f60 || distance_xy(pvars->f500, moby->f10) < 2.5f)) {
                moby_start_action(moby, 0xB, func_L01_004C2178, 0, 0, 0, 0.0f);
            }
        } else if (pvars->f123 != 2 && pvars->f123 != 0xB) {
            func_00480F40(moby);
        }
        break;
    case 6:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        if (set_once(moby)) {
            path_find_best_point_by_id(&pvars->f4F0, &moby->f10, pvars->f3E0, func_0048EB48(pvars->f41C), 0.0f, 0);
        }
        if (pvars->f123 != 2) {
            func_00480EC8(moby, pvars->f4F0, pvars->f498 * 0.016666668f);
            if ((func_004765F0(moby)->f4 & 4) || (func_004765F0(moby)->f4 & 0x200)) {
                moby_start_action(moby, 2, func_L01_004C19B0, 0, 0, 0, 0.0f);
            }
        }
        break;
    case 7:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        if (pvars->f123 != 2) {
            path_find_best_point_by_id(&pvars->f4F0, &moby->f10, pvars->f3E0, func_0048EB48(pvars->f41C), 0.0f, 0);
            moby_start_action(moby, 2, func_L01_004C1A58, 0, 0, 0, 0.0f);
        }
        break;
    case 8:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        if (func_L01_005AB670(moby, pvars->f470, pvars->f498 * 0.016666668f)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 9:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        func_00480EC8(moby, pvars->f4F0, pvars->f498 * 0.016666668f);
        if ((u8)near_goal(moby, pvars)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 10:
        if (set_once(moby)) {
            pvars->f4A0 = rand_int(0, 90);
        }
        active = 0;
        if (timer_tick_short(&pvars->f4A0)) {
            func_L01_004C09C0(moby);
            func_L01_00550790(D_00222B20, moby, &moby->f10, &moby->fF0, 0, 0, 0);
            pvars->f4B0 = 0x8C;
            pvars->f38F = 1;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 11:
        if (set_once(moby)) {
            pvars->f4A0 = rand_int(30, 60);
        }
        func_00480F40(moby);
        if (timer_tick_short(&pvars->f4A0)) {
            func_L01_0055B180(moby, &moby->f10, &moby->fF0, 1, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
        }
        break;
    case 12:
        if (set_once(moby)) {
            pvars->f4A0 = rand_int(0, 90);
            if (pvars->f4CC == 0) {
                func_L01_004C09C0(moby);
                moby_start_action(moby, 9, func_L01_004C17F0, 0, 0, 0, 0.0f);
                moby->f10 = vu0_add_z(moby->f10, vu0_const_x(0x3DCCCCCD));
            }
        }
        moby->f34 &= ~0x1000;
        active = 0;
        if (pvars->f4A0 >= 0 && timer_tick_short(&pvars->f4A0)) {
            pvars->f4B0 = 0x8C;
            moby_start_action(moby, 5, func_L01_004C1350, 0, 0, 0, 0.0f);
            pvars->f4A0 = -1;
        }
        break;
    case 13:
        if (set_once(moby)) {
            {
                Moby *spawned[15];
                s32 first, second;
                vu0_q p2, d2, p3, d3, d4, p4, p5, velocity;
                vu0_q center;
                s32 count;
                s32 i, j, k, m, n;
                f32 angle;
                f32 x;

                center = vu0_add_z(moby->f10, vu0_load_x(pvars->f35C));
                count = 0;
                for (i = 0; i < 15; i++) {
                    if (rand_below(2) == 0) {
                        Moby *piece;
                        s32 delay = 0xB4;

                        func_0046C1D8(moby, &first, &second);
                        {
                            f32 heading = rand_angle();
                            set_polar(&velocity, heading, rand_range(3.0f, 6.0f) * 0.016666668f);
                        }
                        set_z(&velocity, rand_range(3.0f, 6.0f) * 0.016666668f);
                        {
                            Vec rotation;
                            f32 life = rand_range(10.0f, 20.0f);
                            rotation = moby->fF0;
                            piece = moby_spawn_debris(moby, 2, moby->fBC, i, center, &rotation, velocity, 0xFF, 0.0f, life, delay, 0, 0x80, 0);
                        }
                        spawned[count] = piece;
                        if (piece) {
                            count++;
                        }
                    }
                }
                angle = angle_xy(cameras[0], moby->f10);
                x = vec_x_once(center);
                for (j = 19; j >= 0; j--) {
                    s32 spin = rand_range_signed(2.0f, 5.0f);
                    f32 size, speed;
                    u8 *part;

                    set_x(&p2, x + rand_range_signed(0.0f, 0.1f));
                    set_y(&p2, vec_y(center) + rand_range_signed(0.0f, 0.1f));
                    set_z(&p2, vec_z(center) + rand_range_signed(0.0f, 0.1f));
                    size = rand_range(0.7f, 1.4f);
                    speed = rand_range(3.5f, 5.0f);
                    set_polar(&d2, angle_add(angle, rand_range_signed(0.0f, 1.3962634f)), speed * 0.016666668f);
                    set_z(&d2, rand_range(0.0f, 8.0f) * 0.016666668f);
                    part = particle_type_61_spawn(&p2, &d2, rand_int(30, 50), 0x6C182, spin, 0x30, 0x30, 0, size * 210000.0f, size * 0.1f * 210000.0f, 0.0044444446f);
                    if (part) {
                        part[2] = *D_00298958.f1A4;
                    }
                }
                x = vec_x_once(center);
                for (k = 19; k >= 0; k--) {
                    s32 spin = rand_range_signed(2.0f, 5.0f);
                    f32 size, speed;
                    u8 *part;

                    set_x(&p3, x + rand_range_signed(0.0f, 0.1f));
                    set_y(&p3, vec_y(center) + rand_range_signed(0.0f, 0.1f));
                    set_z(&p3, vec_z(center) + rand_range_signed(0.0f, 0.1f));
                    size = rand_range(0.35f, 0.7f);
                    speed = rand_range(3.5f, 5.0f);
                    set_polar(&d3, angle_add(angle, rand_range_signed(0.0f, 1.3962634f)), speed * 0.016666668f);
                    set_z(&d3, rand_range(0.0f, 8.0f) * 0.016666668f);
                    part = particle_type_61_spawn(&p3, &d3, rand_int(30, 50), 0x6C182, spin, 0x30, 0x30, 0, size * 210000.0f, size * 0.05f * 210000.0f, 0.0044444446f);
                    if (part) {
                        part[2] = *D_00298958.f88;
                    }
                }
                x = vec_x_once(center);
                for (m = 9; m >= 0; m--) {
                    u8 *part;

                    func_00472798(&d4, 0.08f, 0.14f);
                    p4 = center;
                    set_x(&p4, x + rand_range(-0.7f, 0.7f));
                    set_y(&p4, vec_y(center) + rand_range(-0.45f, 0.7f));
                    set_z(&p4, vec_z(center) + rand_range(0.0f, 0.7f));
                    {
                        s32 life = rand_int(10, 30);
                        part = particle_type_61_spawn(&p4, &d4, life, 0x5A182, rand_int(-1, -3), 0x20, 0, 0, 210000.0f, 315000.0f, 0.00027777778f);
                    }
                    if (part) {
                        part[3] = rand_below(2) ? 0x48 : 0x44;
                        part[2] = *D_00298958.f5C;
                    }
                }
                for (n = 6; n >= 0; n--) {
                    f32 heading = rand_angle();
                    f32 length = rand_range(0.0f, 3.0f);
                    f32 size = rand_range(0.0f, 1.5f);
                    f32 end = rand_range(3.0f, 5.0f);
                    s32 life = rand_int(100, 160);
                    u8 *part;

                    set_polar(&p5, heading, length);
                    p5 = vu0_add_xyz(p5, moby->f10);
                    part = func_L01_005C8910(&p5, 0x5005D152, 0x0005D152, size, end, life);
                    if (part) {
                        part[3] = rand_below(3) ? 0x48 : 0x44;
                    }
                }
            }
            flash(moby);
            moby_set_state(moby, 0x13, -1);
        }
        break;
    case 19:
        if (set_once(moby)) {
            func_L01_004C0838(moby);
        }
        return;
    case 14:
        if (set_once(moby) && pvars->f4CC != 0) {
            func_L01_004C09C0(moby);
            moby_start_action(moby, 9, func_L01_004C17F0, 0, 0, 0, 0.0f);
            moby->f10 = vu0_add_z(moby->f10, vu0_const_x(0x3DCCCCCD));
        }
        moby->f34 &= ~0x1000;
        break;
    case 18:
        if (set_once(moby)) {
            func_004887D8(moby, 1);
            pvars->f4F0 = vu0_add_xyz(moby->f10, vu0_scale_xyz(moby->fC0, vu0_const_x(0x40C00000)));
            set_z(&pvars->f4F0, collision_ground_height(pvars->f4F0, 0, 0, 0.5f, 32.0f));
            moby->f68 = 2;
            if (pvars->f4A8 >= 0) {
                moby_array[pvars->f4A8].fBE |= 4;
            }
            moby_start_action(moby, 2, func_L01_004C19B0, 1, 0, 0, 0.0f);
        }
        break;
    }
    func_L01_004C11A8(moby);
    func_L01_004C1108(moby, active);
    func_L01_004C0F00(moby);
}

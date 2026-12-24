/* Not matching yet: BYTES 634/7912 (tools/try_func.py func_L01_004BE618 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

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
extern Moby *D_00222D14;
extern vu0_q D_00230280[];
extern Textures D_00298958;

extern s32 func_00453508(s16 *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453BF8(f32, f32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_00472690(void);
extern void func_00472798(vu0_q *, f32, f32);
extern void func_00473A88(void *, s32, s32);
extern f32 func_00473FE8(vu0_q, s32, void *, f32, f32);
extern Motion *func_004765F0(void *);
extern void func_00480EC8(void *, vu0_q, f32);
extern s32 func_00480F40(void *);
extern s32 func_00480FB8(void *, s32, void *, s32, s32, s32, f32);
extern u8 func_00483368(void *);
extern u8 func_004887D8(void *, s32);
extern s32 func_0048EB48(u16);
extern s32 func_00510CA8(void *);
extern Player *func_005112C8(void *);
extern void func_0046C1D8(void *, s32 *, s32 *);
extern Moby *func_0043DAF0(void *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);
extern u8 *func_004149F0(void *, vu0_q *, s32, vu0_q *);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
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
extern u8 *func_L01_005C8910(vu0_q *, s32, s32, s32, f32, f32);
extern f32 func_L01_005D4BF0(void *, void *, void *, s32, f32, s32);

static __inline__ s32 set_once(Moby *moby)
{
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s)
{
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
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

/* The vector of the given length at an angle in the XY plane. */
static __inline__ void set_polar(vu0_q *out, f32 angle, f32 length)
{
    s32 vf15;
    f32 pair[2];
    vu0_q both = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(both);
    pair[1] = vec_y(both);
    *out = copy_xyz(*out, vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0)));
}

static __inline__ vu0_q square_root(vu0_q *saved, vu0_q sum)
{
    vu0_q root;

    __asm__("vsqrt Q, %0x" : : "j"(sum));
    *saved = sum;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "m"(*saved));
    return root;
}

static __inline__ f32 distance_xy(vu0_q a, vu0_q b)
{
    vu0_q scratch[2];

    scratch[1] = square_root(&scratch[0], vu0_sum_xy(vu0_square(vu0_sub_xyz(b, a))));
    return vu0_read_x(scratch[1]);
}

static __inline__ f32 angle_xy(vu0_q to, vu0_q from)
{
    return func_004539F0(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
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
    set_z(&vars->f4F0, func_00473FE8(vars->f4F0, 0, moby, 0.5f, 32.0f));
}

static __inline__ void pick_flank(State *vars)
{
    f32 radius = func_004725D8(8.0f, 13.0f);
    f32 angle = func_00453B10(vars->f518, func_00472630(0.0f, 60.0f) * 0.017453292f);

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
           func_00453BF8(angle_xy(vars->f500, moby->f10), vars->f1C0) < 0.08726646f;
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
    State *vars = moby->fAC;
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
            vars->f4A4 = func_00472590(15, 60);
            vars->f4A0 = func_00472590(120, 360);
            pick_wander(moby, vars);
        }
        if (moby->f20 == 1 && func_L01_004C1260(moby, 1)) {
            break;
        }
        if (vars->f123 == 0) {
            func_00480EC8(moby, vars->f4F0, vars->f498 * 0.016666668f);
            if (((func_004765F0(moby)->f4 & 4) && func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f) || vars->f4A0 == 0) {
                pick_wander(moby, vars);
            }
        } else if (vars->f123 != 2) {
            func_00480F40(moby);
        }
        func_00453508(&vars->f4A4);
        func_00453508(&vars->f4A0);
        break;
    case 2:
        if (func_00483368(moby)) {
            break;
        }
        if (set_once(moby)) {
            vars->f4A4 = func_00472590(0, 30);
            vars->f4A2 = func_00472590(100, 400);
            vars->f4A0 = func_00472590(4, 7) * 60.0f;
        }
        if (vars->f123 == 0 && vars->f4A0 == 0) {
            func_00480FB8(moby, 1, 0, 0, 0, 0, 0.0f);
            vars->f4A0 = func_00472590(2, 5) * 60.0f;
        }
        if (vars->f123 == 0 && vars->f4A2 == 0) {
            func_00473A88(moby, 1, -1);
        }
        if (vars->f123 != 2) {
            func_00480F40(moby);
        }
        func_00453508(&vars->f4A4);
        func_00453508(&vars->f4A2);
        func_00453508(&vars->f4A0);
        func_L01_004C1260(moby, 1);
        break;
    case 3:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        if (set_once(moby)) {
            vars->f4A2 = func_00472590(100, 400);
            pick_flank(vars);
        }
        if (!func_L01_004C1260(moby, 0)) {
            vars->f4A2 = func_00472590(100, 400);
        }
        func_00480EC8(moby, vars->f4F0, vars->f498 * 0.016666668f);
        if ((func_004765F0(moby)->f4 & 4) || (func_004765F0(moby)->f4 & 0x200) ||
            func_00453BF8(vars->f518, angle_xy(vars->f4F0, vars->f500)) > 1.0471976f) {
            pick_flank(vars);
        }
        if (func_00453BF8(vars->f518, angle_xy(moby->f10, vars->f500)) < 1.0471976f &&
            func_L01_0056CCC8(vars->f320, moby, 0)) {
            if (distance_xy(vars->f500, moby->f10) < 14.0f) {
                func_00473A88(moby, 5, -1);
            } else {
                func_00473A88(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (func_00483368(moby)) {
            func_00473A88(moby, 5, -1);
            break;
        }
        active = 0;
        if (set_once(moby)) {
            vars->f4A2 = func_00472590(100, 400);
            vars->f4D4 = func_00472590(140, 320);
            vars->f498 = func_004725D8(8.7f, 9.3f);
            func_L01_005B4FE8(moby, 3, 1);
            if ((vars->f4BE & 4) && vars->f4BF == 0 && (vars->f49C & 0x1F)) {
                func_00480FB8(moby, 6, func_L01_004C1D28, 1, 1, 0, 0.0f);
            }
        }
        if (vars->f123 == 0) {
            if (!func_L01_004C1260(moby, 0)) {
                vars->f4A2 = func_00472590(100, 400);
            }
            if (vars->f60) {
                func_L01_005B4EB0(moby, vars->f60);
            }
            if (distance_xy(vars->f500, moby->f10) < 8.0f) {
                func_L01_005AB0C0(moby, vars->f500, vars->f494 * 0.017453292f, vars->f498 * 0.016666668f);
            } else {
                func_00480EC8(moby, vars->f500, vars->f498 * 0.016666668f);
            }
            if (vars->f60 && fabs_asm(vec_z(vars->f500) - vec_z(moby->f10)) < 2.0f) {
                if ((vars->f4BE & 1) && (vars->f140 == vars->f60 || distance_xy(vars->f500, moby->f10) < 2.5f)) {
                    func_00480FB8(moby, 0xB, func_L01_004C2178, 0, 0, 0, 0.0f);
                } else if ((vars->f4BE & 2) && (vars->f140 == vars->f60 || distance_xy(vars->f500, moby->f10) < 2.5f)) {
                    func_00480FB8(moby, 3, func_L01_004C1828, 0, 0, 0, 0.0f);
                } else if ((vars->f4BE & 2) && func_00510CA8(vars->f60) && get_player(vars->f60)->f2EF4 &&
                           get_player(vars->f60)->f2EF4->f324 && (u8)in_reach(moby, vars)) {
                    func_00480FB8(moby, 3, func_L01_004C1828, 0, 0, 0, 0.0f);
                } else if ((u8)can_leap(moby, vars)) {
                    func_00480FB8(moby, 0xA, func_L01_004C1FE8, 0, 0, 0, 0.0f);
                } else if ((ready = (vars->f4BE & 4) && distance_xy(vars->f500, moby->f10) < 12.0f && vars->f4C8 != 0)) {
                    func_00480FB8(moby, 7, func_L01_004C1E30, 1, 0, 0, 0.0f);
                }
            }
        } else if (vars->f123 != 2 && vars->f123 != 0xA && vars->f123 != 0xB) {
            func_00480F40(moby);
        }
        break;
    case 5:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        if (set_once(moby)) {
            vars->f4A2 = func_00472590(100, 400);
            vars->f4D4 = func_00472590(140, 320);
            func_L01_005B4FE8(moby, 3, 0);
            vars->f498 = func_004725D8(1.7f, 1.7f);
        }
        if (vars->f123 == 0) {
            if (!func_L01_004C1260(moby, 0)) {
                vars->f4A2 = func_00472590(100, 400);
            }
            if (vars->f60) {
                func_L01_005B4EB0(moby, vars->f60);
            }
            if (distance_xy(vars->f500, moby->f10) < 8.0f) {
                func_L01_005AB0C0(moby, vars->f500, vars->f494 * 0.017453292f, vars->f498 * 0.016666668f);
            } else {
                func_00480EC8(moby, vars->f500, vars->f498 * 0.016666668f);
            }
            if (vars->f60 && fabs_asm(vec_z(vars->f500) - vec_z(moby->f10)) < 2.0f &&
                (vars->f140 == vars->f60 || distance_xy(vars->f500, moby->f10) < 2.5f)) {
                func_00480FB8(moby, 0xB, func_L01_004C2178, 0, 0, 0, 0.0f);
            }
        } else if (vars->f123 != 2 && vars->f123 != 0xB) {
            func_00480F40(moby);
        }
        break;
    case 6:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        if (set_once(moby)) {
            func_L01_005D4BF0(&vars->f4F0, &moby->f10, vars->f3E0, func_0048EB48(vars->f41C), 0.0f, 0);
        }
        if (vars->f123 != 2) {
            func_00480EC8(moby, vars->f4F0, vars->f498 * 0.016666668f);
            if ((func_004765F0(moby)->f4 & 4) || (func_004765F0(moby)->f4 & 0x200)) {
                func_00480FB8(moby, 2, func_L01_004C19B0, 0, 0, 0, 0.0f);
            }
        }
        break;
    case 7:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        if (vars->f123 != 2) {
            func_L01_005D4BF0(&vars->f4F0, &moby->f10, vars->f3E0, func_0048EB48(vars->f41C), 0.0f, 0);
            func_00480FB8(moby, 2, func_L01_004C1A58, 0, 0, 0, 0.0f);
        }
        break;
    case 8:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        if (func_L01_005AB670(moby, vars->f470, vars->f498 * 0.016666668f)) {
            func_00473A88(moby, 1, -1);
        }
        break;
    case 9:
        if (func_00483368(moby)) {
            break;
        }
        active = 0;
        func_00480EC8(moby, vars->f4F0, vars->f498 * 0.016666668f);
        if ((u8)near_goal(moby, vars)) {
            func_00473A88(moby, 1, -1);
        }
        break;
    case 10:
        if (set_once(moby)) {
            vars->f4A0 = func_00472590(0, 90);
        }
        active = 0;
        if (func_00453508(&vars->f4A0)) {
            func_L01_004C09C0(moby);
            func_L01_00550790(D_00222B20, moby, &moby->f10, &moby->fF0, 0, 0, 0);
            vars->f4B0 = 0x8C;
            vars->f38F = 1;
            func_00473A88(moby, 1, -1);
        }
        break;
    case 11:
        if (set_once(moby)) {
            vars->f4A0 = func_00472590(30, 60);
        }
        func_00480F40(moby);
        if (func_00453508(&vars->f4A0)) {
            func_L01_0055B180(moby, &moby->f10, &moby->fF0, 1, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
        }
        break;
    case 12:
        if (set_once(moby)) {
            vars->f4A0 = func_00472590(0, 90);
            if (vars->f4CC == 0) {
                func_L01_004C09C0(moby);
                func_00480FB8(moby, 9, func_L01_004C17F0, 0, 0, 0, 0.0f);
                moby->f10 = vu0_add_z(moby->f10, vu0_const_x(0x3DCCCCCD));
            }
        }
        moby->f34 &= ~0x1000;
        active = 0;
        if (vars->f4A0 >= 0 && func_00453508(&vars->f4A0)) {
            vars->f4B0 = 0x8C;
            func_00480FB8(moby, 5, func_L01_004C1350, 0, 0, 0, 0.0f);
            vars->f4A0 = -1;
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

                center = vu0_add_z(moby->f10, vu0_load_x(vars->f35C));
                count = 0;
                for (i = 0; i < 15; i++) {
                    if (func_00472560(2) == 0) {
                        Moby *piece;
                        s32 delay = 0xB4;

                        func_0046C1D8(moby, &first, &second);
                        {
                            f32 heading = func_00472690();
                            set_polar(&velocity, heading, func_004725D8(3.0f, 6.0f) * 0.016666668f);
                        }
                        set_z(&velocity, func_004725D8(3.0f, 6.0f) * 0.016666668f);
                        {
                            Vec rotation;
                            f32 life = func_004725D8(10.0f, 20.0f);
                            rotation = moby->fF0;
                            piece = func_0043DAF0(moby, 2, moby->fBC, i, center, &rotation, velocity, 0xFF, 0.0f, life, delay, 0, 0x80, 0);
                        }
                        spawned[count] = piece;
                        if (piece) {
                            count++;
                        }
                    }
                }
                angle = angle_xy(D_00230280[0], moby->f10);
                for (j = 19; j >= 0; j--) {
                    s32 spin = func_00472630(2.0f, 5.0f);
                    f32 size, speed;
                    u8 *part;

                    set_x(&p2, vec_x(center) + func_00472630(0.0f, 0.1f));
                    set_y(&p2, vec_y(center) + func_00472630(0.0f, 0.1f));
                    set_z(&p2, vec_z(center) + func_00472630(0.0f, 0.1f));
                    size = func_004725D8(0.7f, 1.4f);
                    speed = func_004725D8(3.5f, 5.0f);
                    set_polar(&d2, func_00453B10(angle, func_00472630(0.0f, 1.3962634f)), speed * 0.016666668f);
                    set_z(&d2, func_004725D8(0.0f, 8.0f) * 0.016666668f);
                    part = func_L00_00617B48(&p2, &d2, func_00472590(30, 50), 0x6C182, spin, 0x30, 0x30, 0, size * 210000.0f, size * 0.1f * 210000.0f, 0.0044444446f);
                    if (part) {
                        part[2] = *D_00298958.f1A4;
                    }
                }
                for (k = 19; k >= 0; k--) {
                    s32 spin = func_00472630(2.0f, 5.0f);
                    f32 size, speed;
                    u8 *part;

                    set_x(&p3, vec_x(center) + func_00472630(0.0f, 0.1f));
                    set_y(&p3, vec_y(center) + func_00472630(0.0f, 0.1f));
                    set_z(&p3, vec_z(center) + func_00472630(0.0f, 0.1f));
                    size = func_004725D8(0.35f, 0.7f);
                    speed = func_004725D8(3.5f, 5.0f);
                    set_polar(&d3, func_00453B10(angle, func_00472630(0.0f, 1.3962634f)), speed * 0.016666668f);
                    set_z(&d3, func_004725D8(0.0f, 8.0f) * 0.016666668f);
                    part = func_L00_00617B48(&p3, &d3, func_00472590(30, 50), 0x6C182, spin, 0x30, 0x30, 0, size * 210000.0f, size * 0.05f * 210000.0f, 0.0044444446f);
                    if (part) {
                        part[2] = *D_00298958.f88;
                    }
                }
                for (m = 9; m >= 0; m--) {
                    u8 *part;

                    func_00472798(&d4, 0.08f, 0.14f);
                    p4 = center;
                    set_x(&p4, vec_x(center) + func_004725D8(-0.7f, 0.7f));
                    set_y(&p4, vec_y(center) + func_004725D8(-0.45f, 0.7f));
                    set_z(&p4, vec_z(center) + func_004725D8(0.0f, 0.7f));
                    {
                        s32 life = func_00472590(10, 30);
                        part = func_L00_00617B48(&p4, &d4, life, 0x5A182, func_00472590(-1, -3), 0x20, 0, 0, 210000.0f, 315000.0f, 0.00027777778f);
                    }
                    if (part) {
                        part[3] = func_00472560(2) ? 0x48 : 0x44;
                        part[2] = *D_00298958.f5C;
                    }
                }
                for (n = 6; n >= 0; n--) {
                    f32 heading = func_00472690();
                    f32 length = func_004725D8(0.0f, 3.0f);
                    f32 size = func_004725D8(0.0f, 1.5f);
                    f32 end = func_004725D8(3.0f, 5.0f);
                    s32 life = func_00472590(100, 160);
                    u8 *part;

                    set_polar(&p5, heading, length);
                    p5 = vu0_add_xyz(p5, moby->f10);
                    part = func_L01_005C8910(&p5, 0x5005D152, 0x0005D152, life, size, end);
                    if (part) {
                        part[3] = func_00472560(3) ? 0x48 : 0x44;
                    }
                }
            }
            flash(moby);
            func_00473A88(moby, 0x13, -1);
        }
        break;
    case 19:
        if (set_once(moby)) {
            func_L01_004C0838(moby);
        }
        return;
    case 14:
        if (set_once(moby) && vars->f4CC != 0) {
            func_L01_004C09C0(moby);
            func_00480FB8(moby, 9, func_L01_004C17F0, 0, 0, 0, 0.0f);
            moby->f10 = vu0_add_z(moby->f10, vu0_const_x(0x3DCCCCCD));
        }
        moby->f34 &= ~0x1000;
        break;
    case 18:
        if (set_once(moby)) {
            func_004887D8(moby, 1);
            vars->f4F0 = vu0_add_xyz(moby->f10, vu0_scale_xyz(moby->fC0, vu0_const_x(0x40C00000)));
            set_z(&vars->f4F0, func_00473FE8(vars->f4F0, 0, 0, 0.5f, 32.0f));
            moby->f68 = 2;
            if (vars->f4A8 >= 0) {
                D_00222D14[vars->f4A8].fBE |= 4;
            }
            func_00480FB8(moby, 2, func_L01_004C19B0, 1, 0, 0, 0.0f);
        }
        break;
    }
    func_L01_004C11A8(moby);
    func_L01_004C1108(moby, active);
    func_L01_004C0F00(moby);
}

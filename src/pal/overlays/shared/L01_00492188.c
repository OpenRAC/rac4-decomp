/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[8];
    f32 f8;
} Reach;

typedef struct {
    u8 pad000[0x2B0];
    s32 f2B0;
    u8 pad2B4[0x324 - 0x2B4];
    Reach *f324;
} Ride;

typedef struct {
    u32 handle;
    u8 pad0004[0x2EF4 - 4];
    Ride *f2EF4;
} Entry;

typedef struct {
    u8 pad000[0x50];
    vu0_q f50;
    u32 f60;
    u8 pad064[0x123 - 0x64];
    u8 f123;
    u8 pad124[0x140 - 0x124];
    s32 f140;
    u8 pad144[0x3E0 - 0x144];
    u8 f3E0[0x41C - 0x3E0];
    u16 f41C;
    u8 pad41E[0x470 - 0x41E];
    s32 f470;
    u8 pad474[0x490 - 0x474];
    f32 f490;
    f32 f494;
    f32 f498;
    f32 f49C;
    s32 f4A0;
    s32 f4A4;
    s32 f4A8;
    s32 f4AC;
    s32 f4B0;
    f32 f4B4;
    u8 pad4B8[8];
    vu0_q f4C0;
    vu0_q f4D0;
    vu0_q f4E0;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 entered;
} Moby;

typedef struct {
    s32 f0;
    s32 flags;
    u8 pad08[0xD8 - 8];
    f32 fD8;
    f32 fDC;
} Motion;

extern u32 D_00220C28;
extern s32 D_00220C20;

extern s32 func_00453CE8(s32 *);
extern s32 func_00472E70(s32, s32);
extern void func_00473078(vu0_q *, f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern Motion *func_00476ED0(Moby *);
extern void func_00481810(Moby *, vu0_q, f32);
extern void func_00481888(Moby *);
extern s32 func_00481900(Moby *, s32, void *, s32, s32, s32, f32);
extern s32 func_00483D08(Moby *);
extern s32 func_00483D30(Moby *);
extern s32 func_00511D80(u32);
extern Entry *func_005123A0(u32);
extern s32 func_L01_00492D18(Moby *);
extern void func_L01_00493008(Moby *);
extern void func_L01_004930C0(Moby *);
extern s32 func_L01_00493190(Moby *);
extern s32 func_L01_00493280(Moby *);
extern void func_L01_00493388(Moby *, s32);
extern void func_L01_00493410(Moby *);
extern s32 func_L01_004934B0(Moby *, s32);
extern void func_L01_004935B0(void);
extern void func_L01_00493820(void);
extern void func_L01_004938C8(void);
extern void func_L01_00493A58(void);
extern void func_L01_005AF450(Moby *, vu0_q, f32, f32);
extern s32 func_L01_005AFA00(Moby *, s32, f32);
extern s32 func_L01_005B93B8(Moby *, u32);
extern s32 func_L01_005C1050(u16);
extern void path_find_best_point_by_id(vu0_q *, vu0_q *, void *, s32, f32, s32);

/* Whether this is the first update since the last change of state. */
static __inline__ s32 is_first(Moby *moby) {
    u8 entered = moby->entered;

    if ((entered ^ 1) & 1) {
        moby->entered = entered | 1;
        return 1;
    }
    return 0;
}

/* A time of 60 updates a second in the 50 of this version. */
static __inline__ s32 frames(s32 time) {
    return (time * 5 + 2) / 6;
}

/* The distance of two points on the ground. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The square of the distance of two points on the ground. */
static __inline__ f32 flat_square(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return vu0_read_x(sum[0]);
}

/* The object of a handle, or null when the handle is of another pool. */
static __inline__ Entry *find(u32 handle) {
    Entry *entry = func_005123A0(handle);

    if (entry == NULL) {
        return NULL;
    }
    if ((entry->handle & D_00220C28) >> D_00220C20) {
        entry = NULL;
    }
    return entry;
}

/* Picks a point on the ground round the home of the object. */
static __inline__ void pick_goal(Moby *moby, Vars *vars) {
    f32 ground;

    func_00473078(&vars->f4D0, -vars->f490, vars->f490);
    vars->f4D0 = vu0_add_xyz(vars->f4D0, vars->f4C0);
    ground = collision_ground_height(vars->f4D0, 0, moby, 0.5f, 32.0f);
    vars->f4D0 = vu0_set_z(vars->f4D0, vu0_float_x(ground));
}

static __inline__ f32 rise(Moby *moby, Vars *vars) {
    return fabs_asm(vu0_lane_z(vars->f50) - vu0_lane_z(moby->position));
}

/* Runs the state of a walking enemy: it wanders round its home, waits, follows its target and attacks when near. */
void func_L01_00492188(Moby *moby) {
    Vars *vars = moby->vars;
    s32 shown = 1;
    s32 arrived;

    func_L01_00492D18(moby);
    func_L01_00493190(moby);
    switch (moby->state) {
    case 1:
    case 11:
        if (func_00483D30(moby)) {
            break;
        }
        if (is_first(moby)) {
            vars->f4A8 = frames(func_00472E70(15, 60));
            vars->f4A4 = frames(func_00472E70(100, 300));
            pick_goal(moby, vars);
        }
        if (moby->state == 1 && func_L01_004934B0(moby, 1)) {
            break;
        }
        if (vars->f123 == 0) {
            func_00481810(moby, vars->f4D0, vars->f4B4 * 0.020000001f);
            if (((func_00476ED0(moby)->flags & 4) && func_00476ED0(moby)->fDC == 0.0f &&
                 func_00476ED0(moby)->fD8 == 0.0f) ||
                func_00453CE8(&vars->f4A4)) {
                func_00481900(moby, func_00472E70(3, 4), NULL, 0, 0, 0, 0.0f);
                pick_goal(moby, vars);
                vars->f4A4 = frames(func_00472E70(100, 300));
            }
        } else if (vars->f123 != 7) {
            func_00481888(moby);
        }
        func_00453CE8(&vars->f4A8);
        break;
    case 2:
        if (func_00483D30(moby)) {
            break;
        }
        if (is_first(moby)) {
            vars->f4A8 = frames(func_00472E70(0, 30));
            vars->f4A0 = frames(func_00472E70(100, 400));
            vars->f4A4 = func_00472E70(2, 5) * 50.0f;
        }
        if (vars->f123 == 0 && vars->f4A4 == 0) {
            func_00481900(moby, func_00472E70(3, 4), NULL, 0, 0, 0, 0.0f);
            vars->f4A4 = func_00472E70(2, 5) * 50.0f;
        }
        if (vars->f123 == 0 && vars->f4A0 == 0) {
            func_00474368(moby, 1, -1);
        }
        if (vars->f123 != 7) {
            func_00481888(moby);
        }
        func_00453CE8(&vars->f4A8);
        func_00453CE8(&vars->f4A0);
        func_00453CE8(&vars->f4A4);
        func_L01_004934B0(moby, 1);
        break;
    case 3:
        if (func_00483D30(moby)) {
            break;
        }
        shown = 0;
        if (is_first(moby)) {
            vars->f4A0 = frames(func_00472E70(100, 400));
        }
        if (vars->f123 == 0) {
            if (func_L01_004934B0(moby, 0) == 0) {
                vars->f4A0 = frames(func_00472E70(100, 400));
            }
            if (vars->f60 != 0) {
                func_L01_005B93B8(moby, vars->f60);
            }
            if (flat_distance(moby->position, vars->f4E0) < 20.0f) {
                func_L01_005AF450(moby, vars->f4E0, vars->f494 * 0.017453292f, vars->f4B4 * 0.020000001f);
            } else {
                func_00481810(moby, vars->f4E0, vars->f4B4 * 0.020000001f);
            }
            if (vars->f60 != 0) {
                if (func_00511D80(vars->f60) && find(vars->f60)->f2EF4 && find(vars->f60)->f2EF4->f324) {
                    if (vars->f140 != find(vars->f60)->f2EF4->f2B0) {
                        s32 near = 0;

                        if (flat_distance(moby->position, vars->f50) < find(vars->f60)->f2EF4->f324->f8 &&
                            rise(moby, vars) < 4.0f) {
                            near = 1;
                        }
                        if (!(u8)near) {
                            break;
                        }
                    }
                    func_00481900(moby, 5, func_L01_004935B0, 0, 0, 0, 13.0f);
                } else {
                    s32 near = 0;

                    if (flat_distance(moby->position, vars->f50) < 1.75f &&
                        rise(moby, vars) < 4.0f) {
                        near = 1;
                    }
                    if ((u8)near) {
                        func_00481900(moby, 5, func_L01_004935B0, 0, 0, 0, 13.0f);
                    }
                }
            }
        } else if (vars->f123 != 7 && vars->f123 != 5) {
            func_00481888(moby);
        }
        break;
    case 4:
        if (func_00483D30(moby)) {
            break;
        }
        shown = 0;
        if (is_first(moby)) {
            path_find_best_point_by_id(&vars->f4D0, &moby->position, vars->f3E0, func_L01_005C1050(vars->f41C), 0.0f, 0);
        }
        if (func_00483D08(moby) == 7) {
            break;
        }
        func_00481810(moby, vars->f4D0, vars->f4B4 * 0.020000001f);
        if ((func_00476ED0(moby)->flags & 4) || (func_00476ED0(moby)->flags & 0x200)) {
            func_00481900(moby, 7, func_L01_00493820, 0, 0, 0, 0.0f);
        }
        break;
    case 5:
        if (func_00483D30(moby)) {
            break;
        }
        if (func_00483D08(moby) == 7) {
            break;
        }
        path_find_best_point_by_id(&vars->f4D0, &moby->position, vars->f3E0, func_L01_005C1050(vars->f41C), 0.0f, 0);
        func_00481900(moby, 7, func_L01_004938C8, 0, 0, 0, 0.0f);
        break;
    case 6:
        if (func_00483D30(moby)) {
            break;
        }
        shown = 0;
        if (func_L01_005AFA00(moby, vars->f470, vars->f4B4 * 0.020000001f)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 7:
        if (func_00483D30(moby)) {
            break;
        }
        shown = 0;
        func_00481810(moby, vars->f4D0, vars->f4B4 * 0.020000001f);
        arrived = flat_square(moby->position, vars->f4D0) < vars->f49C * vars->f49C;
        if ((u8)arrived) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 8:
        if (is_first(moby)) {
            vars->f4A4 = frames(func_00472E70(15, 45));
        }
        shown = 0;
        if (vars->f4A4 >= 0) {
            if (func_00453CE8(&vars->f4A4)) {
                func_L01_004930C0(moby);
                vars->f4B0 = 25;
                func_00481900(moby, 1, func_L01_00493A58, 1, 0, 0, 0.0f);
                vars->f4A4 = -1;
            }
        }
        break;
    case 10:
        if (is_first(moby)) {
            func_L01_00493008(moby);
        }
        break;
    case 9:
    case 12:
    case 13:
        break;
    }
    func_L01_00493410(moby);
    func_L01_00493388(moby, shown);
    func_L01_00493280(moby);
}
